#include "xmc_gpio.h"
#include "xmc_i2s.h"



// REQUIRES: An empty USIC channel and 3 pins to configure as BCLK, SD, and WS
// MODIFIES: channel
// EFFECTS: Initializes and configures a USIC channel for I2S communication given BCLK, SD, 
// and WS pin locations
static void init_mic_i2s_master(XMC_USIC_CH_t *const channel, XMC_GPIO_PORT_t *const SD_port , const uint8_t SD_pin, XMC_GPIO_PORT_t *const SCK_port , const uint8_t SCK_pin, XMC_GPIO_PORT_t *const WS_port , const uint8_t WS_pin);

// REQUIRES: An empty USIC channel and an audio buffer array
// MODIFIES: audio_capture[256] and captured_words
// EFFECTS: Fills up the audio buffer with 256 samples.
static void capture_audio_block(XMC_USIC_CH_t *const I2S_channel, int16_t audio_capture[256], uint32_t captured_words);