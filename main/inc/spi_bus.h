#ifndef SPI_BUS_H
#define SPI_BUS_H

#define MOSI 9
#define MISO 10
#define SCLK 11
#define DISPLAY_CS 46

#define MHZ 1000000 


#include <stdint.h>



/* -- Initializes SPI Pins & Config -- */
void spi_init();

/* -- Transmitting Data / Commands for Display -- */
void transmit_display_command(uint8_t cmd);
void transmit_display_data_poll(const void *data, size_t len);
void transmit_display_data_dma(const void *data, size_t len);

/* -- Receiving Data from SD Card -- */
void receieve_sd_data();

#endif