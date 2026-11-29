#ifndef SD_CARD_H
#define SD_CARD_H

#define SD_CS 12

#include "driver/sdspi_host.h"
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include <stdio.h>


/* -- Initalize SPI Peripheral -- */
void sd_init();



#endif