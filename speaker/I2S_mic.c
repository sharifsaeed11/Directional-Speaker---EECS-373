#include "xmc_gpio.h"
#include "xmc_i2s.h"
#include "I2S_mic.h"

static void init_mic_i2s_master(XMC_USIC_CH_t *const channel, XMC_GPIO_PORT_t *const SD_port , const uint8_t SD_pin, XMC_GPIO_PORT_t *const SCK_port , const uint8_t SCK_pin, XMC_GPIO_PORT_t *const WS_port , const uint8_t WS_pin)
{
    // XMC_USIC_CH_t *const channel = XMC_I2S1_CH1;

    const XMC_I2S_CH_CONFIG_t config = {
        .baudrate = 3072000U,
        .bus_mode = XMC_I2S_CH_BUS_MODE_MASTER,
        .data_bits = 16U,
        .frame_length = 16U,
        .data_delayed_sclk_periods = 1U,
        .wa_inversion = XMC_I2S_CH_WA_POLARITY_DIRECT,
    };

    /* Microphone SD -> P3.14 -> USIC1_CH1 DX0B. */
    XMC_GPIO_SetMode(SD_port, SD_pin, XMC_GPIO_MODE_INPUT_TRISTATE);

    XMC_I2S_CH_Init(channel, &config);
    XMC_I2S_CH_SetSystemWordLength(channel, 32U);
    XMC_I2S_CH_SetBitOrderMsbFirst(channel);
    XMC_I2S_CH_SetInputSource(channel, XMC_I2S_CH_INPUT_DIN0, 1U);
    XMC_I2S_CH_ConfigureShiftClockOutput(
        channel, XMC_I2S_CH_BRG_SHIFT_CLOCK_OUTPUT_SCLK);

    XMC_I2S_CH_Start(channel);

    /* Enable the clock outputs after starting the I²S peripheral. */
    XMC_GPIO_SetMode(SCK_port, SCK_pin, XMC_GPIO_MODE_OUTPUT_PUSH_PULL_ALT2);
    XMC_GPIO_SetMode(WS_port, WS_pin, XMC_GPIO_MODE_OUTPUT_PUSH_PULL_ALT2);
}




static void capture_audio_block(XMC_USIC_CH_t *const I2S_channel, int16_t audio_capture[256], uint32_t captured_words)
{
    XMC_USIC_CH_t *const i2s = I2S_channel;

    /* RBUFSR bits 13 and 14 indicate valid receive data. */
    const uint32_t rx_valid = (1UL << 13) | (1UL << 14);

    captured_words = 0U;

    while (captured_words < 256) {
        if ((i2s->RBUFSR & rx_valid) != 0U) {
            audio_capture[captured_words] = (int16_t)XMC_I2S_CH_GetReceivedData(i2s);
            ++captured_words;
        }
    }
}
