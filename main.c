#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "esp_rom_sys.h"   // <- precisa incluir para usar esp_rom_delay_us

#define TRIG_PIN GPIO_NUM_5
#define ECHO_PIN GPIO_NUM_18
#define LED_PIN GPIO_NUM_21
#define BUZZER_PIN GPIO_NUM_19

void trigger_ultrasonic() {
    gpio_set_level(TRIG_PIN, 0);
    esp_rom_delay_us(2);
    gpio_set_level(TRIG_PIN, 1);
    esp_rom_delay_us(10);
    gpio_set_level(TRIG_PIN, 0);
}

long read_distance_cm() {
    trigger_ultrasonic();

    while (gpio_get_level(ECHO_PIN) == 0);
    long start = esp_timer_get_time();

    while (gpio_get_level(ECHO_PIN) == 1);
    long end = esp_timer_get_time();

    long duration = end - start;
    long distance = duration * 0.034 / 2; // cálculo em cm
    return distance;
}

void app_main() {
    gpio_set_direction(TRIG_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(ECHO_PIN, GPIO_MODE_INPUT);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(BUZZER_PIN, GPIO_MODE_OUTPUT);

    while (1) {
        long distancia = read_distance_cm();
        ESP_LOGI("SENSOR", "Distancia: %ld cm", distancia);

        if (distancia > 0 && distancia < 150) {
            gpio_set_level(LED_PIN, 1);
            gpio_set_level(BUZZER_PIN, 1);
        } else {
            gpio_set_level(LED_PIN, 0);
            gpio_set_level(BUZZER_PIN, 0);
        }

        vTaskDelay(pdMS_TO_TICKS(300));
    }
}