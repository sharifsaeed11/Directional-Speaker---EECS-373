#include "xmc_gpio.h"
#include "xmc_i2s.h"
#include "I2S_mic.h"

////////////////////////////////
#include <xmc_dma.h>
#include <xmc_usic.h>

#define DMA_CH          3U
#define DMA_BLOCK_SIZE  256U

// static uint16_t dma_rx_buffer[DMA_BLOCK_SIZE];

static XMC_DMA_CH_CONFIG_t dma_ch3_config =
{
  .enable_interrupt       = true,
  .src_transfer_width     = XMC_DMA_CH_TRANSFER_WIDTH_16,
  .dst_transfer_width     = XMC_DMA_CH_TRANSFER_WIDTH_16,
  .src_address_count_mode = XMC_DMA_CH_ADDRESS_COUNT_MODE_NO_CHANGE,
  .dst_address_count_mode = XMC_DMA_CH_ADDRESS_COUNT_MODE_INCREMENT,
  .src_burst_length       = XMC_DMA_CH_BURST_LENGTH_1,
  .dst_burst_length       = XMC_DMA_CH_BURST_LENGTH_1,
  .enable_src_gather      = false,
  .enable_dst_scatter     = false,
  .transfer_flow          = XMC_DMA_CH_TRANSFER_FLOW_P2M_DMA,

  .src_addr               = (uint32_t)&(USIC0_CH1->RBUF),   /* or &USIC0_CH1->OUTR if using the RX FIFO */
//   .dst_addr               = (uint32_t)&dma_rx_buffer[0],
  .dst_addr               = (uint32_t)0x00000000,
  .linked_list_pointer    = NULL,

  .block_size             = DMA_BLOCK_SIZE,
  .transfer_type          = XMC_DMA_CH_TRANSFER_TYPE_SINGLE_BLOCK,
  .priority               = XMC_DMA_CH_PRIORITY_0,

  .src_handshaking        = XMC_DMA_CH_SRC_HANDSHAKING_HARDWARE,
  .src_peripheral_request = DMA0_PERIPHERAL_REQUEST_USIC0_SR0_0,  /* see xmc4_dma_map.h */
  .dst_handshaking        = XMC_DMA_CH_DST_HANDSHAKING_SOFTWARE
};

void DMA_Ch3_Init(void)
{
  /* Route USIC0_CH1 receive events to service request output SR0 */
  XMC_USIC_CH_SetInterruptNodePointer((XMC_USIC_CH_t*) USIC0_CH1,
                                      XMC_USIC_CH_INTERRUPT_NODE_POINTER_RECEIVE, 0U);
  XMC_USIC_CH_SetInterruptNodePointer((XMC_USIC_CH_t*)USIC0_CH1,
                                      XMC_USIC_CH_INTERRUPT_NODE_POINTER_ALTERNATE_RECEIVE, 0U);
  XMC_USIC_CH_EnableEvent((XMC_USIC_CH_t*)USIC0_CH1,
                          XMC_USIC_CH_EVENT_STANDARD_RECEIVE | XMC_USIC_CH_EVENT_ALTERNATIVE_RECEIVE);

  /* GPDMA0 + channel 3 */
  XMC_DMA_Init(XMC_DMA0);
  XMC_DMA_CH_Init(XMC_DMA0, DMA_CH, &dma_ch3_config);

//   /* Optional: interrupt on block complete */
//   XMC_DMA_CH_EnableEvent(XMC_DMA0, DMA_CH, XMC_DMA_CH_EVENT_BLOCK_TRANSFER_COMPLETE);
//   NVIC_SetPriority(GPDMA0_0_IRQn, 63U);
//   NVIC_EnableIRQ(GPDMA0_0_IRQn);

//   XMC_DMA_CH_Enable(XMC_DMA0, DMA_CH);
}

// void GPDMA0_0_IRQHandler(void)
// {
//   uint32_t event = XMC_DMA_CH_GetEventStatus(XMC_DMA0, DMA_CH);

//   if (event & XMC_DMA_CH_EVENT_BLOCK_TRANSFER_COMPLETE)
//   {
//     XMC_DMA_CH_ClearEventStatus(XMC_DMA0, DMA_CH, XMC_DMA_CH_EVENT_BLOCK_TRANSFER_COMPLETE);
//     /* 256 half-words now in dma_rx_buffer. Re-arm if needed: */
//     /* XMC_DMA_CH_SetBlockSize(XMC_DMA0, DMA_CH, DMA_BLOCK_SIZE);
//        XMC_DMA_CH_SetDestinationAddress(XMC_DMA0, DMA_CH, (uint32_t)dma_rx_buffer);
//        XMC_DMA_CH_Enable(XMC_DMA0, DMA_CH); */
//   }
// }




///////////

void init_mic_i2s_master(XMC_USIC_CH_t *const channel, XMC_GPIO_PORT_t *const SD_port , const uint8_t SD_pin, XMC_GPIO_PORT_t *const SCK_port , const uint8_t SCK_pin, XMC_GPIO_PORT_t *const WS_port , const uint8_t WS_pin)
{
    // XMC_USIC_CH_t *const channel = XMC_I2S1_CH1;
    DMA_Ch3_Init();

    const XMC_I2S_CH_CONFIG_t config = {
  
        // .baudrate = 3072000U,
        .baudrate = 2560000U,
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

    /////////////////////////

    /* Route receive events to service request output SR0 (DMA/IRQ trigger). */
    XMC_I2S_CH_SelectInterruptNodePointer(channel,
                                          XMC_I2S_CH_INTERRUPT_NODE_POINTER_RECEIVE, 0U);
    XMC_I2S_CH_SelectInterruptNodePointer(channel,
                                          XMC_I2S_CH_INTERRUPT_NODE_POINTER_ALTERNATE_RECEIVE, 0U);
    XMC_I2S_CH_EnableEvent(channel,
                           XMC_I2S_CH_EVENT_STANDARD_RECEIVE |
                           XMC_I2S_CH_EVENT_ALTERNATIVE_RECEIVE);
    /////////////////////////
    XMC_I2S_CH_Start(channel);

    /* Enable the clock outputs after starting the I²S peripheral. */
    XMC_GPIO_SetMode(SCK_port, SCK_pin, XMC_GPIO_MODE_OUTPUT_PUSH_PULL_ALT2);
    XMC_GPIO_SetMode(WS_port, WS_pin, XMC_GPIO_MODE_OUTPUT_PUSH_PULL_ALT2);
}




void capture_audio_block(XMC_USIC_CH_t *const I2S_channel, int16_t audio_capture[256], uint32_t captured_words)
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
