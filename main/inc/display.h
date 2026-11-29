#ifndef DISPLAY_H
#define DISPLAY_H

#define DISPLAY_WIDTH   160
#define DISPLAY_HEIGHT  80
#define DISPLAY_SIZE DISPLAY_WIDTH * DISPLAY_HEIGHT
#define DISPLAY_DC_PIN 3 

/* -- ST7735s Commands (pg. 104 & 107) -- */
#define SWRESET 0x01 // Software Reset
#define SLPOUT  0x11 // Sleep Off
#define INVON	0x21 // Inversion On
#define INVOFF  0x20 // Inversion Off	 
#define DISPON	0x29 // Display On
#define DISOFF  0x28 // Display Off
#define CASET	0x2A // Column Address Set
#define RASET	0x2B // Row Address Set
#define RAMWR	0x2C // Memory Write
#define RAMRD   0x2E // Memory Read
#define MADCTL	0x36 // Memory Data Access Control
#define COLMOD	0x3A // Interface Pixel Format

#define COLOR_DEPTH 0x05
#define PORTRAIT    0x00
#define LANDSCAPE   0x20


#define COL_OFFSET 1
#define ROW_OFFSET 26

#include <stdint.h>
#include "lvgl.h"

void display_init();
void scroll_wheel_init();
void my_lcd_send_cmd(lv_display_t *disp, const uint8_t *cmd, size_t cmd_size, const uint8_t *param,
size_t param_size);
void my_lcd_send_color(lv_display_t *disp, const uint8_t *cmd, size_t cmd_size, uint8_t *param,
size_t param_size);

void display_send_command(const uint8_t cmd);
void display_send_data(const void *data, size_t len);

void display_draw_window(uint16_t x1, uint16_t x2, uint16_t y1, uint16_t y2, uint8_t *image, size_t image_len);

void set_full_window_color();

#endif