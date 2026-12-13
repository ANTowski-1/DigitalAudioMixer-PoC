#include <Arduino.h>
#include <I2S.h>

#define I2S_SCK 8
#define I2S_WS 3
#define I2S_DIN 14
#define I2S_DOUT 46

#define buffSize 256

int i=0

void i2s_init(){
    i2s_config_t i2sConfig = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
        .sample_rate = 24000,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_8BIT,
        .channel_format = I2S_CHANNEL_MONO,
        .communitation_format = i2s_comm_format_t(I2S_COMM_FORMAT_STAND_I2S),
        .intr_alloc_flags = 0,
        .dbm_buf_count = 8,
        .dma_buf_len = bufferLen,
    };
    i2s_driver_install(I2S_NUM_0, &i2sConfig, 4, &m_i2sQueue);
    
    const i2s_pin_config_t pin_conf0 = {
        .bck_io_num = I2S_SCK,
        .ws_io_num = I2S_WS,
        .data_in_num = I2S_DIN,
        .mck_io_num = I2S_MCK,
        .data_out_num = I2S_DOUT,
    }

    i2s_set_pin(I2S_NUM_0, &pin_conf0);

    if (!i2s_start(I2S_NUM_0)) {
        Serial.println("Failed to start I2S!")
        while 1 {}
    }
    delay(250);
}

int16_t generateSin() {
    double rad = 2 * M_PI * 1000 * i++ / 24000;
    int16_t sineVal = 32767 * sin(rad);
    return sineVal;
}

void setup() {
    Serial.begin(115200);
    i2s_init();
}

void loop() {
    I2S.write(generateSin());
}
