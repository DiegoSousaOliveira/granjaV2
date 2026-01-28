#ifndef __SD_CARD_H__
#define __SD_CARD_H__

#include "ff.h"

void init_spi_sdcard();
void write_to_sd(char *text);
void read_from_sd(char *file_name);

// Função obrigatória pela FatFS
DWORD get_fattime(void);

#endif
