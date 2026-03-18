#include <stdio.h>
#include "driver/ledc.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Definições do PWM
#define LEDC_GPIO              17
#define LEDC_SPEED_MODE        LEDC_LOW_SPEED_MODE
#define LEDC_CHANNEL           LEDC_CHANNEL_0
#define LEDC_TIMER             LEDC_TIMER_0
#define LEDC_DUTY_RES          LEDC_TIMER_13_BIT
#define LEDC_FREQUENCY         5000

void app_main(void)
{
    // Timer
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_SPEED_MODE,
        .timer_num        = LEDC_TIMER,
        .duty_resolution  = LEDC_DUTY_RES,
        .freq_hz          = LEDC_FREQUENCY,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ledc_timer_config(&ledc_timer);

    // Canal
    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_SPEED_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = LEDC_GPIO,
        .duty           = 0,
        .hpoint         = 0
    };
    ledc_channel_config(&ledc_channel);

    printf("PWM Iniciado no GPIO %d\n", LEDC_GPIO);

    while (1) {

        // Fade IN (aumenta brilho)
        for (int i = 0; i < 8192; i += 100) {
            ledc_set_duty(LEDC_SPEED_MODE, LEDC_CHANNEL, i);
            ledc_update_duty(LEDC_SPEED_MODE, LEDC_CHANNEL);
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        // Fade OUT (diminui brilho)
        for (int i = 8191; i > 0; i -= 100) {
            ledc_set_duty(LEDC_SPEED_MODE, LEDC_CHANNEL, i);
            ledc_update_duty(LEDC_SPEED_MODE, LEDC_CHANNEL);
            vTaskDelay(pdMS_TO_TICKS(10));
        }
    }
}