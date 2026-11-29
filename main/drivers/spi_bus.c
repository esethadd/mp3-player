#include "spi_bus.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include <string.h>
#include <stdbool.h>

static spi_device_handle_t display_handle;

void spi_init() {
    spi_bus_config_t spi_config = {
        .mosi_io_num = MOSI,
        .miso_io_num = MISO,
        .sclk_io_num = SCLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1
    };

    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &spi_config,SPI_DMA_CH_AUTO));

    spi_device_interface_config_t display_config = {
        .clock_speed_hz = 10 * MHZ,
        .duty_cycle_pos = 0,
        .mode = 0,
        .spics_io_num = DISPLAY_CS,
        .queue_size = 1
    };

    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &display_config, &display_handle));
}

/*
void transmit_spi_poll(void *data, int len, devices_t device) {
    spi_transaction_t trans = {
        .length = len,
        .tx_buffer = (uint8_t*)data
    };

    switch (device) {
        case DISPLAY:
            spi_device_polling_transmit(display_handle, &trans);
            break;
        
        case SD_CARD:
            spi_device_polling_transmit(sd_handle, &trans);
            break;
        
        default:
            break;
    }
}
*/


/* -- Display Commands -- */
void transmit_display_command(uint8_t cmd) {
    spi_transaction_t trans = {
        .length = 8,
        .tx_buffer = &cmd
    };

    spi_device_polling_transmit(display_handle, &trans);
   
}
void transmit_display_data_poll(const void *data, size_t len) {
    spi_transaction_t trans = {
        .length = len * 8,
        .tx_buffer = data
    };

    spi_device_polling_transmit(display_handle, &trans);
}

/* -- MicroSD Card Commands -- */
void receieve_sd_data() {

}