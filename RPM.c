#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"
#include "RPM.h"

// ---------------- CONFIGURAÇÕES ----------------
#define IR_SENSOR_GPIO      3
#define PULSES_PER_REV      1
#define WINDOW_MS           500
#define DEBOUNCE_US         1000
#define ENABLE_PULLUP       1

// ---------------- VARIÁVEIS ----------------
static volatile uint32_t pulse_count = 0;
static volatile uint32_t last_pulse_snapshot = 0;
static volatile float last_rpm = 0.0f;
static volatile uint64_t last_pulse_time_us = 0;

// ---------------- GPIO ISR ----------------
void gpio_irq_handler(uint gpio, uint32_t events) {

    if ((gpio == IR_SENSOR_GPIO) && (events & GPIO_IRQ_EDGE_FALL)) {
        uint64_t now = time_us_64();

        if (now - last_pulse_time_us >= DEBOUNCE_US) {
            pulse_count++;
            last_pulse_time_us = now;
        }
    }
}

// ---------------- TIMER: cálculo do RPM ----------------
bool repeating_timer_cb(struct repeating_timer *t) {
    
    last_pulse_snapshot = pulse_count;
    pulse_count = 0;

    float window_s = WINDOW_MS / 1000.0f;
    float revs = (float)last_pulse_snapshot / PULSES_PER_REV;
    last_rpm = (revs / window_s) * 60.0f;

    return true;
}

// ---------------- FUNÇÕES PÚBLICAS ----------------

void rpm_init() {
    stdio_init_all();
    sleep_ms(1000);

    printf("\n=== Tacômetro com Sensor IR ===\n");
    printf("GPIO: %d | Pulsos/volta: %d | Janela: %d ms\n",
           IR_SENSOR_GPIO, PULSES_PER_REV, WINDOW_MS);

    gpio_init(IR_SENSOR_GPIO);
    gpio_set_dir(IR_SENSOR_GPIO, GPIO_IN);

#if ENABLE_PULLUP
    gpio_pull_up(IR_SENSOR_GPIO);
#else
    gpio_disable_pulls(IR_SENSOR_GPIO);
#endif

    gpio_set_irq_enabled_with_callback(IR_SENSOR_GPIO, GPIO_IRQ_EDGE_FALL,
                                       true, &gpio_irq_handler);

    static struct repeating_timer timer;
    add_repeating_timer_ms(-WINDOW_MS, repeating_timer_cb, NULL, &timer);
}

float rpm_get_value() {
    return last_rpm;
}

uint32_t rpm_get_pulses() {
    return last_pulse_snapshot;
}
