#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "ff.h"
#include "sd_card.h"

// SPI Pines
#define PIN_MISO 16
#define PIN_CS   17
#define PIN_SCK  18
#define PIN_MOSI 19

FATFS fs;
FIL fil;

// ---- Timestamp FatFS ----
DWORD get_fattime(void) {
    return ((DWORD)(2025 - 1980) << 25)
         | ((DWORD)7 << 21)
         | ((DWORD)9 << 16)
         | ((DWORD)16 << 11)
         | ((DWORD)45 << 5)
         | ((DWORD)0 >> 1);
}

// ---- Configuração SPI ----
void init_spi_sdcard() {
    spi_init(spi0, 1000 * 1000);
    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    
    gpio_init(PIN_CS);
    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_put(PIN_CS, 1);
}

// ---- Escrever no SD ----
void write_to_sd(char *text) {
    FRESULT fr;

    fr = f_mount(&fs, "", 1);
    if (fr != FR_OK) {
        printf("❌ Erro ao montar SD: %d\n", fr);
        return;
    }

    fr = f_open(&fil, "rpm_data.txt", FA_WRITE | FA_OPEN_ALWAYS);
    if (fr == FR_OK) {
        f_lseek(&fil, f_size(&fil));

        UINT bw;
        fr = f_write(&fil, text, strlen(text), &bw);

        if (bw == strlen(text))
            printf("✔ Gravado no SD (%u bytes)\n", bw);

        f_close(&fil);
    }
}

// ---- Ler arquivo ----
void read_from_sd(char *file_name) {
    FRESULT fr;
    char buffer[128];
    UINT br;

    fr = f_open(&fil, file_name, FA_READ);
    if (fr != FR_OK) {
        printf("❌ Erro ao abrir %s (ERRO: %d)\n", file_name, fr);
        return;
    }

    printf("📄 Conteúdo de %s:\n", file_name);

    do {
        fr = f_read(&fil, buffer, sizeof(buffer) - 1, &br);
        if (fr != FR_OK) break;

        buffer[br] = 0;
        printf("%s", buffer);

    } while (br == sizeof(buffer) - 1);

    f_close(&fil);
}
