#include <Arduino.h>
#include <driver/dac_cosine.h>


dac_cosine_handle_t cw1 = NULL;

void start(int freq) { 
    if (cw1) {dac_cosine_stop(cw1); dac_cosine_del_channel(cw1); cw1 = NULL;}

    dac_cosine_config_t conf1 = {
        .chan_id = DAC_CHAN_1,
        .freq_hz = freq,
        .flags = {.force_set_freq = true },
    };
    ESP_ERROR_CHECK(dac_cosine_new_channel(&conf1, &cw1));
    ESP_ERROR_CHECK(dac_cosine_start(cw1));
    Serial.print("Sin started with freq of: ");
    Serial.println(freq);
}

void setup(){
    Serial.begin(115200);
    start(400);
}

void loop() {

}