#include <Arduino.h>
#include <driver/dac_continuous.h>
#include "rickroll.h"

dac_continuous_handle_t cw1 = NULL;

void start() { 
    dac_continuous_config_t conf1 = {
        .chan_mask = DAC_CHANNEL_MASK_CH1,
        .desc_num = 4,
        .buf_size = 2048,
        .freq_hz = 16000,
        .offset = 0,
        .clk_src = DAC_DIGI_CLK_SRC_APLL,
        .chan_mode = DAC_CHANNEL_MODE_SIMUL,
    };
    ESP_ERROR_CHECK(dac_continuous_new_channels(&conf1, &cw1));
    ESP_ERROR_CHECK(dac_continuous_enable(cw1));
    Serial.print("Sin started with freq of: ");
}

// void i2s_init(){
//     i2s_config_t i2sConfig = {
//         .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX | I2S_MODE_DAC_BUILT_IN),
//         .sample_rate = m+sample_generator->SampleRate(),
//         .bits_per_sample = I2S_BITS_PER_SAMPLE_8BIT,
//         .channel_format = I2S_CHANNEL_MONO,
//         .communitation_format = (i2s_comm_format_t)(I2S_COMM_FORMAT_I2S_MSB),
//         .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
//         .dbm_buf_count = 4,
//         .dma_buf_len = 64,
//     };
//     i2s_driver_install(I2S_NUM_0, &i2sConfig, 4, &m_i2sQueue);
//     i2s_set_dac_mode(I2S_DAC_CHANNEL_BOTH_EN)
// }

void setup(){
    Serial.begin(115200);
    start();
}

void loop() {
    uint32_t t0 = millis();
    ESP_ERROR_CHECK(dac_continuous_write(cw1, (uint8_t *)audioSamples, AUDIO_LEN, NULL, -1));
    Serial.printf("Played in %lu ms\n", millis() - t0);
    delay(52000);
}