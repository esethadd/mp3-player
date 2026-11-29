#include "display.h"
#include "spi_bus.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"



static lv_display_t *display = NULL;
static lv_color_t *buf1 = NULL;
static lv_color_t *buf2 = NULL;

static const uint8_t color_depth = COLOR_DEPTH;

void display_init() {

    spi_init();

    gpio_config_t display_gpio_config = {
        .pin_bit_mask = (1ULL << DISPLAY_DC_PIN),
        .mode = GPIO_MODE_OUTPUT
    };

    ESP_ERROR_CHECK(gpio_config(&display_gpio_config));


    display = lv_st7735_create(DISPLAY_HEIGHT, DISPLAY_WIDTH, LV_LCD_FLAG_NONE, 
        my_lcd_send_cmd, my_lcd_send_color);

    lv_display_set_rotation(display, LV_DISPLAY_ROTATION_90);
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565_SWAPPED);
    lv_lcd_generic_mipi_set_invert(display, true);

    uint16_t buf_size = DISPLAY_SIZE / 10 * 2;
    buf1 = heap_caps_malloc(buf_size, MALLOC_CAP_DMA);
    buf2 = heap_caps_malloc(buf_size, MALLOC_CAP_DMA);

    assert(buf1 != NULL && buf2 != NULL);
    
    lv_display_set_buffers(display, buf1, buf2, buf_size, LV_DISPLAY_RENDER_MODE_PARTIAL);   
    
    lv_st7735_set_gap(display, COL_OFFSET, ROW_OFFSET);
}

/* Send short command to the LCD. This function shall wait until the transaction finishes. */
void my_lcd_send_cmd(lv_display_t *disp, const uint8_t *cmd, size_t cmd_size, const uint8_t *param,size_t param_size) { 
    display_send_command(*cmd);
    if (param_size > 0) {
        display_send_data(param, param_size);
    }

}

/* Send large array of pixel data to the LCD. This function can do the transfer in the background. */
void my_lcd_send_color(lv_display_t *disp, const uint8_t *cmd, size_t cmd_size, uint8_t *param, size_t param_size) {
    display_send_command(*cmd);
    display_send_data(param, param_size);
    lv_display_flush_ready(disp);
}

/* -- Testing TFT w/o LVGL -- */
void display_draw_window(uint16_t x1, uint16_t x2, uint16_t y1, uint16_t y2, uint8_t *image, size_t image_len) {

    display_send_command(SWRESET);
    vTaskDelay(pdMS_TO_TICKS(120));

    display_send_command(SLPOUT);
    vTaskDelay(pdMS_TO_TICKS(120));

    display_send_command(COLMOD);
    display_send_data(&color_depth, sizeof(uint8_t));

    display_send_command(INVON);
    display_send_command(DISPON);

    display_send_command(MADCTL);
    const uint8_t tilt = LANDSCAPE;
    display_send_data(&tilt, sizeof(uint8_t));

    if (image_len > DISPLAY_SIZE) {return;}

    display_send_command(CASET);
    uint16_t XS =  COL_OFFSET + x1;   
    uint16_t XE =  XS + DISPLAY_WIDTH - 1 - x2;
    uint8_t col[4] = { XS >> 8, XS & 0xFF, XE >> 8, XE & 0xFF };
    display_send_data(col, sizeof(col));

    display_send_command(RASET);
    uint16_t YS = ROW_OFFSET + y1;
    uint16_t YE = YS + DISPLAY_HEIGHT - 1 - y2;
    uint8_t row[4] = { YS >> 8, YS & 0xFF, YE >> 8, YE & 0xFF };
    display_send_data(row, sizeof(row));


    display_send_command(RAMWR);
    
    
}


void set_full_window_color() {

    display_send_command(SWRESET);
    vTaskDelay(pdMS_TO_TICKS(120));

    display_send_command(SLPOUT);
    vTaskDelay(pdMS_TO_TICKS(120));

    display_send_command(COLMOD);
    display_send_data(&color_depth, sizeof(uint8_t));

    display_send_command(INVON);
    display_send_command(DISPON);

    display_send_command(MADCTL);
    const uint8_t tilt = LANDSCAPE;
    display_send_data(&tilt, sizeof(uint8_t));

    display_send_command(CASET);
    uint16_t XS =  COL_OFFSET;   
    uint16_t XE =  XS + DISPLAY_WIDTH - 1;
    uint8_t col[4] = { XS >> 8, XS & 0xFF, XE >> 8, XE & 0xFF };
    display_send_data(col, sizeof(col));

    display_send_command(RASET);
    uint16_t YS = ROW_OFFSET;
    uint16_t YE = YS + DISPLAY_HEIGHT - 1;
    uint8_t row[4] = { YS >> 8, YS & 0xFF, YE >> 8, YE & 0xFF };
    display_send_data(row, sizeof(row));


    display_send_command(RAMWR);
    /*
    uint16_t color = 0xE73F;
    for (int i = 0;i < DISPLAY_WIDTH; i++){ 
        fb[2*i]     = color >> 8;          
        fb[2*i + 1] = color & 0xFF;
    }

    for (int i = 0; i< DISPLAY_HEIGHT; i++) {
        display_send_data(fb, sizeof(fb));
    }
    */
}


void display_send_command(uint8_t cmd) {
    ESP_ERROR_CHECK(gpio_set_level(DISPLAY_DC_PIN, 0));
    transmit_display_command(cmd);
}
void display_send_data(const void *data, size_t len) {
    ESP_ERROR_CHECK(gpio_set_level(DISPLAY_DC_PIN, 1));
    transmit_display_data_poll(data, len);
}