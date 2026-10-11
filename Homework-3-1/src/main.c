/*
 * SPDX-FileCopyrightText: 2010-2026 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <inttypes.h>
#include "driver/gpio.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"

#define GPIO_LED 16
#define LDR_PIN ADC_CHANNEL_3 
#define LDR_ADC_UNIT ADC_UNIT_1
#define LDR_ADC_ATTEN ADC_ATTEN_DB_12
#define bufferSize 10

static const char *TAG = "example";

int calculate_sma(int *buffer, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += buffer[i];
    }
    return sum / size;
}


void app_main(void)
{
    // Кофнігуація ADC
    adc_oneshot_unit_handle_t adc_handle;
    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = LDR_ADC_UNIT
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &adc_handle));
    adc_oneshot_chan_cfg_t channel_config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = LDR_ADC_ATTEN,
    };

    // Кофнігурація ADC каналу
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, LDR_PIN, &channel_config));

    // Кофнігурація GPIO для світлодіода
    gpio_config_t led_gpio_conf = {
        .pin_bit_mask = (1ULL << GPIO_LED),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&led_gpio_conf);

    // Кофнігурація ADC калібрації
    adc_cali_handle_t calibration_handle;
    adc_cali_curve_fitting_config_t calibration_cfg = {
        .unit_id = LDR_ADC_UNIT,
        .chan = LDR_PIN,
        .atten = LDR_ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_ERROR_CHECK(adc_cali_create_scheme_curve_fitting(&calibration_cfg, &calibration_handle));

    // Ініціалізація змінних для обчислення ковзного середнього
    int buffer[bufferSize] = {0};
    int buf_index = 0;
    int sum = 0;
    int count = 0; 
    int THRESHOLD = 50;
    int previous_sma = -1;

    while (1) {
        int raw = 0, mv = 0;
        // Зчитування значення з ADC
        ESP_ERROR_CHECK(adc_oneshot_read(adc_handle, LDR_PIN, &raw));

        // Перетворення сирого значення в мілівольти
        ESP_ERROR_CHECK(adc_cali_raw_to_voltage(calibration_handle, raw, &mv));
        printf("Raw: %d  Voltage: %d mV\n", raw, mv);
        
        if(buf_index < bufferSize) {
            // Додавання нового значення в буфер
            buffer[buf_index] = mv;
            buf_index++;
        } 
        else {
            sum = calculate_sma(buffer, bufferSize);

            if (previous_sma >= 0) {
                int delta = sum - previous_sma;

                // Перевірка зміни середнього значення і керування світлодіодом
                // Якщо напруга зростає, вимикаємо світлодіод (0)
                if (delta > THRESHOLD) {
                    printf("Getting LIGHTER (delta=%d)\n", delta);
                    gpio_set_level(GPIO_LED, 0);
                }
                // якщо зменшується - вмикаємо (1)
                 else if (delta < -THRESHOLD) {
                    printf("Getting DARKER (delta=%d)\n", delta);
                    gpio_set_level(GPIO_LED, 1);
                } else {
                    printf("Stable (delta=%d)\n", delta);
                }
            }
            printf("Average Voltage: %d mV\n", sum);

            // Оновлення попереднього середнього значення
            previous_sma = sum;

            // Cкидання індексу буфера
            buf_index = 0;
            buffer[buf_index] = mv;
        }

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
