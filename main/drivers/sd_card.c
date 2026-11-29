#include "sd_card.h"
#include <stdbool.h>
#include <dirent.h>
#include <sys/stat.h>

static sdmmc_card_t *sd_info;
static const char *base_path = "/sdcard";



void sd_init() {
    sdspi_device_config_t sd_config = SDSPI_DEVICE_CONFIG_DEFAULT();
    sd_config.host_id = SPI2_HOST;
    sd_config.gpio_cs = SD_CS;    

    const sdmmc_host_t host_config_input = SDSPI_HOST_DEFAULT();

    esp_vfs_fat_mount_config_t mount_config = VFS_FAT_MOUNT_DEFAULT_CONFIG();

    mount_config.format_if_mount_failed = 0;
    mount_config.max_files = 2;
    
    
    esp_vfs_fat_sdspi_mount(base_path, &host_config_input, &sd_config, &mount_config, &sd_info);
    //esp_vfs_fat_sdcard_unmount

}

void test() { 
    //opendir @ /sdcard, while(readdir != NULL), 
}