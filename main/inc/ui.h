#ifndef UI_H
#define UI_H

#include <stdint.h>
#include "lvgl.h"
#include "input_manager.h"


/* -- Number of rows visible in a scroll list at once -- */
#define UI_LIST_VISIBLE_ROWS    3

/* -- Left/right padding inside a row -- */
#define UI_LIST_ROW_PAD         4

/* -- Space between the text and the image -- */
#define UI_LIST_ROW_GAP         4


/* -- 0: stop at first/last row | 1: wrap around -- */
#define UI_LIST_WRAP            0

/* -- Furthest a row is pushed by the scroll effect -- */
#define UI_LIST_EFFECT_MAX_PX   6


/* -- UI task settings -- */
#define UI_TASK_STACK_SIZE      8192
#define UI_TASK_PRIORITY        2
#define UI_TASK_MAX_WAIT_MS     50

/* -- Scroll list colors -- */
#define UI_COLOR_BG         lv_color_hex(0x2C1608)
#define UI_COLOR_TEXT       lv_color_hex(0xFFFFFF)
#define UI_COLOR_SELECT_BG  lv_color_hex(0x654321)
#define UI_COLOR_SELECT_TXT lv_color_hex(0xFFFFFF)

/* -- Child index of the label inside a row -- */
#define UI_ROW_LABEL_INDEX  0


/* -- Album Cover Flow -- */
#define UI_COVER_ROW_HEIGHT     60

/* -- Cover in the middle -- */
#define UI_COVER_SIZE           56

/* -- Covers one step or more away from the middle -- */
#define UI_COVER_SIDE_SIZE      36

/* -- Distance between cover centers -- */
#define UI_COVER_PITCH          40

/* -- 0: stop at first/last cover | 1: wrap around -- */
#define UI_COVER_WRAP           0

/* -- Cover Flow colors -- */
#define UI_COLOR_COVER_CENTER   lv_color_hex(0x654321)
#define UI_COLOR_COVER_SIDE     lv_color_hex(0x7B3F00)
#define UI_COLOR_COVER_BORDER   lv_color_hex(0xC0C0C0)

/* -- Playback Strip -- */
#define UI_STRIP_HEIGHT         18
#define UI_STRIP_PAD            4
#define UI_BAR_HEIGHT           3

/* -- Playbar colors -- */
#define UI_COLOR_BAR_TRACK      lv_color_hex(0x404040)
#define UI_COLOR_BAR_FILL       lv_color_hex(0xFFFFFF)

/* -- Grey covers shown until the SD card is added -- */
#define UI_MUSIC_PLACEHOLDER_COVERS 5

/* -- Smallest Montserrat font enabled, falls back to the default font -- */
#if LV_FONT_MONTSERRAT_10
#define UI_FONT_SMALL   (&lv_font_montserrat_10)
#elif LV_FONT_MONTSERRAT_12
#define UI_FONT_SMALL   (&lv_font_montserrat_12)
#else
#define UI_FONT_SMALL   LV_FONT_DEFAULT
#endif


typedef enum {
    MUSIC = 1,
    ARTISTS,
    ALBUMS,
    SHUFFLE,
    SETTINGS,
    MAIN = 0
} menu_state_t;

/* -- Scroll list state, selected is -1 while the list is empty -- */
typedef struct {
    int32_t selected;
} ui_list_t;

/* -- Cover Flow state, selected is -1 while there are no covers -- */
typedef struct {
    int32_t selected;
} ui_coverflow_t;

/* -- Music screen parts -- */
typedef struct {
    lv_obj_t *covers;
    lv_obj_t *time;
    lv_obj_t *bar;
} ui_music_t;

/* -- Index of the song currently playing -- */
typedef struct {
    int32_t current_song;
} ui_cover_t;



/* -- Starts LVGL, the display and the UI task -- */
void ui_init(void);

#endif
