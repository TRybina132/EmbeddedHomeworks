#include <stdio.h>
#include <inttypes.h>
#include "driver/gpio.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"

#define POTENTIOMETER_PIN ADC_CHANNEL_5
#define POTENTIOMETER_ADC_UNIT ADC_UNIT_1
#define POTENTIOMETER_ADC_ATTEN ADC_ATTEN_DB_12

void app_main() {
    adc_oneshot_unit_handle_t adc_handle;
    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = POTENTIOMETER_ADC_UNIT
    };
    
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &adc_handle));

    adc_oneshot_chan_cfg_t channel_config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = POTENTIOMETER_ADC_ATTEN,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, POTENTIOMETER_PIN, &channel_config));

  adc_cali_handle_t calibration_handle;
    adc_cali_curve_fitting_config_t calibration_cfg = {
        .unit_id = POTENTIOMETER_ADC_UNIT,
        .chan = POTENTIOMETER_PIN,
        .atten = POTENTIOMETER_ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_ERROR_CHECK(adc_cali_create_scheme_curve_fitting(&calibration_cfg, &calibration_handle));

    
    int raw = 0, mv = 0;
    while(1){
        ESP_ERROR_CHECK(adc_oneshot_read(adc_handle, POTENTIOMETER_PIN, &raw));

        ESP_ERROR_CHECK(adc_cali_raw_to_voltage(calibration_handle, raw, &mv));
        printf("Raw: %d  Voltage: %d mV\n", raw, mv);
        
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}