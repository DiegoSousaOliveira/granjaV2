#include <stdio.h>
#include <string.h>

#include "pico/stdlib.h"
#include "hardware/rtc.h"

#include "sd_card.h"
#include "RPM.h"

int main() {
    stdio_init_all();
    sleep_ms(1500);

    //init_spi_sdcard();
    rpm_init();

    // Inicializa o RTC no sistema
    rtc_init();

    datetime_t t = {
        .year = 2026,
        .month = 1,
        .day = 20,
        .dotw = 4, // 0 = domingo
        .hour = 15,
        .min = 35,
        .sec = 0
    };

    rtc_set_datetime(&t);

    char text[200];
    char file_name[] = "rpm_data.txt";

    while (true) {
        datetime_t now;
        rtc_get_datetime(&now);

        float rpm = rpm_get_value();
        uint32_t pulses = rpm_get_pulses();

        printf("RPM: %0.2f | pulses: %d\n", rpm, pulses);

        /*if (rpm > 0) {
            snprintf(text, sizeof(text),
                "%02d/%02d/%04d %02d:%02d:%02d | RPM: %.2f | Pulses: %lu\n",
                now.day, now.month, now.year,
                now.hour, now.min, now.sec,
                rpm, pulses);

            printf("%s", text);

            write_to_sd(text);
        }*/

        sleep_ms(1000);
    }
}
