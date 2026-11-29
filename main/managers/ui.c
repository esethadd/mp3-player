#include "ui.h"
#include "display.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <assert.h>   


static lv_obj_t *main_list = NULL;
static lv_obj_t *music_ui = NULL;

static uint32_t ui_tick_get_cb();
static void ui_task(void *arg);

/* -- Scroll List Widget -- */

/* -- Creates an empty scroll list that fills its parent -- */
static lv_obj_t *ui_list_create(lv_obj_t *parent);
static void ui_list_add_item(lv_obj_t *list, const char *text, const void *icon);

/* -- Moves the selection by step rows (+ down, - up) and scrolls to it -- */
static void ui_list_move(lv_obj_t *list, int32_t step);

/* -- Index of the selected row, -1 if the list is empty -- */
static int32_t ui_list_get_selected(lv_obj_t *list);


/* -- Cover Flow Widget -- */
/* -- Middle cover is full size, the others shrink and darken further out. UI task only -- */

/* -- Creates an empty cover row, full width and UI_COVER_ROW_HEIGHT tall -- */
static lv_obj_t *ui_coverflow_create(lv_obj_t *parent);

/* -- Adds a grey placeholder cover to the end of the row, the first cover added gets selected -- */
static void ui_coverflow_add_cover(lv_obj_t *row);

/* -- Moves the selection by step covers (+ right, - left) and slides it to the middle -- */
static void ui_coverflow_move(lv_obj_t *row, int32_t step);

/* -- Index of the selected cover, -1 if the row is empty -- */
static int32_t ui_coverflow_get_selected(lv_obj_t *row);


/* -- Music Screen Widget -- */
/* -- Cover Flow on top, |<< 0:00 ━━━━ >>| strip on the bottom. UI task only -- */

/* -- Creates the music screen filled with placeholder covers -- */
static lv_obj_t *ui_music_create(lv_obj_t *parent);
static void ui_music_move(lv_obj_t *music, int32_t step);
static void ui_music_set_time(lv_obj_t *music, uint32_t seconds);
static void ui_music_set_progress(lv_obj_t *music, int32_t percent);


/* -- Input handlers -- */
static void forward_handler();
static void back_handler();
static void up_handler();
static void down_handler();
static void confirm_handler();
static void cw_handler();
static void ccw_handler();

/* -- Menu Builders -- */
static void ui_build_main_menu();
static void ui_build_shuffle_menu();
static void ui_build_music_menu();
static void ui_build_artists_menu();
static void ui_build_albums_menu();
static void ui_build_settings_menu();
static void ui_go_to_main_menu();

/* -- Cover Flow Internals -- */
static void ui_coverflow_scroll_cb(lv_event_t *e);
static void ui_coverflow_apply_effect(lv_obj_t *row);

/* -- Scroll list Internals -- */
static void ui_list_delete_cb(lv_event_t *e);
static void ui_list_scroll_cb(lv_event_t *e);
static void ui_list_apply_scroll_effect(lv_obj_t *list);
static void ui_list_set_row_selected(lv_obj_t *row, bool selected);

/* -- Sends an input to the matching handler -- */
static void ui_handle_input(Inputs_t input);


static menu_state_t menu_state = MAIN;
static void (*menu_create[])(void) = {
        ui_build_music_menu,
        ui_build_artists_menu,
        ui_build_albums_menu,
        ui_build_shuffle_menu,
        ui_build_settings_menu
    };

/* -- UI Menu, Display Driver, and Task Setup -- */

void ui_init() {
    lv_init();
    lv_tick_set_cb(ui_tick_get_cb);

    display_init();

    
    ui_build_main_menu();

    BaseType_t created = xTaskCreate(
        ui_task,
        "ui_task",
        UI_TASK_STACK_SIZE,
        NULL,
        UI_TASK_PRIORITY,
        NULL
    );
    assert(created == pdPASS);
}

static uint32_t ui_tick_get_cb() {
    return pdTICKS_TO_MS(xTaskGetTickCount());
}

/* -- Poll Input Manager. Change screen depending on input -- */
static void ui_task(void *arg) {
    Inputs_t input;

    while (1) {
        uint32_t wait_ms = lv_timer_handler();

        if (wait_ms > UI_TASK_MAX_WAIT_MS) { 
            wait_ms = UI_TASK_MAX_WAIT_MS;
        }

        TickType_t wait_ticks = pdMS_TO_TICKS(wait_ms);
        if (wait_ticks == 0) {
            wait_ticks = 1; 
        }

        if (input_manager_receieve(&input, wait_ticks)) {
            do {
                ui_handle_input(input);
            } while (input_manager_receieve(&input, 0));
        }
    }
}

static void ui_handle_input(Inputs_t input) {
    switch (input) {
        case SCROLL_CW:
            cw_handler();
            break;

        case DOWN:
            down_handler();
            break;

        case SCROLL_CCW:
            ccw_handler();
            break;

        case UP:
            up_handler();
            break;

        case CONFIRM:
            confirm_handler();
            break;

        case BACK:
            back_handler();
            break;

        case FORWARD:
            forward_handler();
            break;

        default:
            break;
    }
}

/* -- Input Handlers Depending on Menu State -- */

static void forward_handler() {
    switch(menu_state) {
        case MUSIC:
            break;
        case ARTISTS:
            break;
        case ALBUMS:
            break;
        case SHUFFLE:
            // skip song
            break;
        case SETTINGS:
            break;
        case MAIN:
            break;
        default:
            break;
    }
}

static void back_handler() {
    switch(menu_state) {
        case MUSIC:
            break;
        case ARTISTS:
            break;
        case ALBUMS:
            break;
        case SHUFFLE:
            ui_go_to_main_menu();
            break;
        case SETTINGS:
            break;
        case MAIN:
            break;
        default:
            break;
    }
}

static void up_handler() {
    switch(menu_state) {
        case MUSIC:
            // increase volume
            break;
        case ARTISTS:
            break;
        case ALBUMS:
            break;
        case SHUFFLE:
            // increase volume
            break;
        case SETTINGS:
            break;
        case MAIN:
            break;
        default:
            break;
    }
}

static void down_handler() {
    switch(menu_state) {
        case MUSIC:
            break;
        case ARTISTS:
            break;
        case ALBUMS:
            break;
        case SHUFFLE:
            // decrease volume
            break;
        case SETTINGS:
            break;
        case MAIN:
            break;
        default:
            break;
    }
}

static void confirm_handler() {
    switch(menu_state) {
        case MUSIC:
            break;
        case ARTISTS:
            break;
        case ALBUMS:
            break;
        case SHUFFLE:
            break;
        case SETTINGS:
            break;
        case MAIN:
            int8_t row_index = ui_list_get_selected(main_list);
            menu_state = row_index + 1;

            lv_obj_clean(lv_screen_active()); // lv_obj_delete(main_list);
            main_list = NULL;
            menu_create[row_index]();
            break;
        default:
            break;
    }
}

static void cw_handler() {
    switch(menu_state) {
        case MUSIC:
            break;
        case ARTISTS:
            break;
        case ALBUMS:
            break;
        case SHUFFLE:
            ui_music_move(music_ui, 1);
            break;
        case SETTINGS:
            break;
        case MAIN:
            ui_list_move(main_list, 1);
            break;
        default:
            break;
    }
}

static void ccw_handler() {
    switch(menu_state) {
        case MUSIC:
            break;
        case ARTISTS:
            break;
        case ALBUMS:
            break;
        case SHUFFLE:
            ui_music_move(music_ui, -1);
            break;
        case SETTINGS:
            break;
        case MAIN:
            ui_list_move(main_list, -1);
            break;
        default:
            break;
    }
}


/* -- Menu Builders -- */

static void ui_build_main_menu() {
    lv_obj_t *screen = lv_screen_active();
    lv_obj_set_style_bg_color(screen, UI_COLOR_BG, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

    main_list = ui_list_create(screen);

    // later:  add custom lv_image_dsc_t images for symbols instead of LV
    ui_list_add_item(main_list, "Music",     LV_SYMBOL_AUDIO);
    ui_list_add_item(main_list, "Artists",   LV_SYMBOL_HOME);
    ui_list_add_item(main_list, "Albums",    LV_SYMBOL_DIRECTORY);
    ui_list_add_item(main_list, "Shuffle",   LV_SYMBOL_SHUFFLE);
    ui_list_add_item(main_list, "Settings",  LV_SYMBOL_SETTINGS);
}

static void ui_build_music_menu() {printf("MUSIC MENU\n");}
static void ui_build_artists_menu() {printf("ARTISTS MENU\n");}
static void ui_build_albums_menu() {printf("ALBUMS MENU\n");}

static void ui_build_shuffle_menu() {
    printf("SHUFFLE MENU\n");
    lv_obj_t *screen = lv_screen_active();
    lv_obj_set_style_bg_color(screen, UI_COLOR_BG, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

    music_ui = ui_music_create(screen);
}

static void ui_build_settings_menu() {printf("SETTINGS MENU\n");}


/* -- Music Screen Widget -- */
lv_obj_t *ui_music_create(lv_obj_t *parent) {
    ui_music_t *state = lv_malloc(sizeof(ui_music_t));
    assert(state != NULL);

    lv_obj_t *music = lv_obj_create(parent);
    lv_obj_remove_style_all(music);
    lv_obj_set_size(music, LV_PCT(100), LV_PCT(100));
    lv_obj_set_scrollable(music, false);

    lv_obj_set_style_text_color(music, UI_COLOR_TEXT, LV_PART_MAIN);
    lv_obj_set_style_text_font(music, UI_FONT_SMALL, LV_PART_MAIN);

    // Cover Flow
    state->covers = ui_coverflow_create(music);
    lv_obj_align(state->covers, LV_ALIGN_TOP_MID, 0, 0);

    // Playback strip
    lv_obj_t *strip = lv_obj_create(music);
    lv_obj_remove_style_all(strip);
    lv_obj_set_scrollable(strip, false);
    lv_obj_set_size(strip, LV_PCT(100), UI_STRIP_HEIGHT);
    lv_obj_align(strip, LV_ALIGN_BOTTOM_MID, 0, 0);

    lv_obj_set_flex_flow(strip, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(strip, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_hor(strip, UI_STRIP_PAD, LV_PART_MAIN);
    lv_obj_set_style_pad_column(strip, UI_STRIP_PAD, LV_PART_MAIN);

    lv_obj_t *prev = lv_label_create(strip);
    lv_label_set_text(prev, LV_SYMBOL_PREV);

    state->time = lv_label_create(strip);
    lv_label_set_text(state->time, "0:00");

    state->bar = lv_bar_create(strip);
    lv_obj_remove_style_all(state->bar); // Drop the theme's look, styled below
    lv_obj_set_height(state->bar, UI_BAR_HEIGHT);
    lv_obj_set_flex_grow(state->bar, 1); // Takes all the width the labels don't use
    lv_obj_set_style_bg_color(state->bar, UI_COLOR_BAR_TRACK, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(state->bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(state->bar, UI_COLOR_BAR_FILL, LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(state->bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_bar_set_range(state->bar, 0, 100);
    lv_bar_set_value(state->bar, 0, LV_ANIM_OFF);

    lv_obj_t *next = lv_label_create(strip);
    lv_label_set_text(next, LV_SYMBOL_NEXT);

    lv_obj_set_user_data(music, state);
    lv_obj_add_event_cb(music, ui_list_delete_cb, LV_EVENT_DELETE, NULL); 

    // later: one cover per song once sd.c/.h is written
    for (int32_t i = 0; i < UI_MUSIC_PLACEHOLDER_COVERS; i++) {
        ui_coverflow_add_cover(state->covers);
    }

    return music;
}

/* -- Helpers -- */
static void ui_go_to_main_menu() {
    menu_state_t previous = menu_state;

    lv_obj_clean(lv_screen_active()); // Also frees each widget's state through its delete callback
    music_ui = NULL;
    main_list = NULL;

    menu_state = MAIN;
    ui_build_main_menu();
    ui_list_move(main_list, (int32_t)previous - 1);
}

static void ui_music_move(lv_obj_t *music, int32_t step) {
    ui_music_t *state = lv_obj_get_user_data(music);
    ui_coverflow_move(state->covers, step);

    // later: load the new song here, then reset the time and playbar
}

static void ui_music_set_time(lv_obj_t *music, uint32_t seconds) {
    ui_music_t *state = lv_obj_get_user_data(music);
    lv_label_set_text_fmt(state->time, "%lu:%02lu",
                          (unsigned long)(seconds / 60), (unsigned long)(seconds % 60));
}

static void ui_music_set_progress(lv_obj_t *music, int32_t percent) {
    ui_music_t *state = lv_obj_get_user_data(music);
    lv_bar_set_value(state->bar, LV_CLAMP(0, percent, 100), LV_ANIM_OFF);
}


/* -- Cover Flow Widget --
   Covers aren't laid out with flex: each one sits at index * UI_COVER_PITCH, so
   they can overlap and the middle one can be moved on top without shifting the row. */
static lv_obj_t *ui_coverflow_create(lv_obj_t *parent) {
    ui_coverflow_t *state = lv_malloc(sizeof(ui_coverflow_t));
    assert(state != NULL);
    state->selected = -1;

    lv_obj_t *row = lv_obj_create(parent);
    lv_obj_remove_style_all(row);
    lv_obj_set_size(row, LV_PCT(100), UI_COVER_ROW_HEIGHT);
    lv_obj_set_scroll_dir(row, LV_DIR_HOR);
    lv_obj_set_scrollbar_mode(row, LV_SCROLLBAR_MODE_OFF);

    // Lets the first and last cover reach the middle of the screen
    lv_obj_set_style_pad_hor(row, (DISPLAY_WIDTH - UI_COVER_SIZE) / 2, LV_PART_MAIN);

    lv_obj_set_user_data(row, state);
    lv_obj_add_event_cb(row, ui_list_delete_cb, LV_EVENT_DELETE, NULL); // Just frees the user data
    lv_obj_add_event_cb(row, ui_coverflow_scroll_cb, LV_EVENT_SCROLL, NULL);

    return row;
}

static void ui_coverflow_add_cover(lv_obj_t *row) {
    ui_coverflow_t *state = lv_obj_get_user_data(row);
    int32_t index = (int32_t)lv_obj_get_child_count(row);

    // Grey placeholder. Becomes an lv_image once there's album art
    lv_obj_t *cover = lv_obj_create(row);
    lv_obj_remove_style_all(cover);
    lv_obj_set_scrollable(cover, false);
    lv_obj_set_clickable(cover, false);
    lv_obj_set_size(cover, UI_COVER_SIZE, UI_COVER_SIZE);
    lv_obj_align(cover, LV_ALIGN_LEFT_MID, index * UI_COVER_PITCH, 0);

    lv_obj_set_style_bg_opa(cover, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_color(cover, UI_COLOR_COVER_BORDER, LV_PART_MAIN);
    lv_obj_set_style_border_width(cover, 1, LV_PART_MAIN);

    // Shrink toward the cover's own center, not its top left corner
    lv_obj_set_style_transform_pivot_x(cover, LV_PCT(50), LV_PART_MAIN);
    lv_obj_set_style_transform_pivot_y(cover, LV_PCT(50), LV_PART_MAIN);

    if (state->selected < 0) {
        state->selected = 0;
    }

    lv_obj_update_layout(row); // The effect needs the cover's final position
    ui_coverflow_apply_effect(row);
}

static void ui_coverflow_move(lv_obj_t *row, int32_t step) {
    ui_coverflow_t *state = lv_obj_get_user_data(row);
    int32_t count = (int32_t)lv_obj_get_child_count(row);

    if (count == 0) {
        return;
    }

    int32_t next = state->selected + step;

#if UI_COVER_WRAP
    next = ((next % count) + count) % count;
#else
    next = LV_CLAMP(0, next, count - 1);
#endif

    if (next == state->selected) {
        return;
    }

    state->selected = next;

    // Cover i is centered when the row is scrolled by i pitches
    lv_obj_scroll_to_x(row, next * UI_COVER_PITCH, LV_ANIM_ON);
}

static int32_t ui_coverflow_get_selected(lv_obj_t *row) {
    ui_coverflow_t *state = lv_obj_get_user_data(row);
    return state->selected;
}

static void ui_coverflow_scroll_cb(lv_event_t *e) {
    ui_coverflow_apply_effect(lv_event_get_current_target_obj(e));
}

/* -- Runs on every frame of a slide. Scales and darkens each cover by its
   distance from the middle, and keeps the closest one drawn on top. -- */
static void ui_coverflow_apply_effect(lv_obj_t *row) {
    lv_area_t row_area;
    lv_obj_get_coords(row, &row_area);

    const int32_t side_scale = (LV_SCALE_NONE * UI_COVER_SIDE_SIZE) / UI_COVER_SIZE;
    int32_t center_x = row_area.x1 + (lv_area_get_width(&row_area) / 2);
    uint32_t count = lv_obj_get_child_count(row);

    lv_obj_t *closest = NULL;
    int32_t closest_distance = INT32_MAX;

    for (uint32_t i = 0; i < count; i++) {
        lv_obj_t *cover = lv_obj_get_child(row, (int32_t)i);

        lv_area_t cover_area;
        lv_obj_get_coords(cover, &cover_area); // Layout position, ignores the scale

        int32_t cover_center_x = cover_area.x1 + (lv_area_get_width(&cover_area) / 2);
        int32_t distance = LV_ABS(cover_center_x - center_x);

        if (distance < closest_distance) {
            closest_distance = distance;
            closest = cover;
        }

        distance = LV_MIN(distance, UI_COVER_PITCH);

        // 0 in the middle, 255 one pitch away or further
        int32_t away = (distance * 255) / UI_COVER_PITCH;

        int32_t scale = LV_SCALE_NONE - ((LV_SCALE_NONE - side_scale) * distance) / UI_COVER_PITCH;
        lv_obj_set_style_transform_scale(cover, scale, LV_PART_MAIN);

        lv_color_t color = lv_color_mix(UI_COLOR_COVER_SIDE, UI_COLOR_COVER_CENTER, (uint8_t)away);
        lv_obj_set_style_bg_color(cover, color, LV_PART_MAIN);
        lv_obj_set_style_border_opa(cover, (lv_opa_t)(LV_OPA_COVER - away), LV_PART_MAIN);
    }

    // Children are drawn in order, so the last one ends up on top
    if (closest != NULL && lv_obj_get_index(closest) != (int32_t)count - 1) {
        lv_obj_move_foreground(closest);
    }
}

/* -- Scroll List Widget -- */
static lv_obj_t *ui_list_create(lv_obj_t *parent) {
    ui_list_t *state = lv_malloc(sizeof(ui_list_t));
    assert(state != NULL);
    state->selected = -1;

    lv_obj_t *list = lv_obj_create(parent);
    lv_obj_remove_style_all(list); 
    lv_obj_set_size(list, LV_PCT(100), LV_PCT(100));
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_OFF);

    lv_obj_set_user_data(list, state);
    lv_obj_add_event_cb(list, ui_list_delete_cb, LV_EVENT_DELETE, NULL);
    lv_obj_add_event_cb(list, ui_list_scroll_cb, LV_EVENT_SCROLL, NULL);

    return list;
}

static void ui_list_add_item(lv_obj_t *list, const char *text, const void *icon) {
    ui_list_t *state = lv_obj_get_user_data(list);

    lv_obj_t *row = lv_obj_create(list);
    lv_obj_remove_style_all(row);
    lv_obj_set_scrollable(row, false);
    lv_obj_set_clickable(row, false);
    lv_obj_set_size(row, LV_PCT(100), DISPLAY_HEIGHT / UI_LIST_VISIBLE_ROWS);

    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_hor(row, UI_LIST_ROW_PAD, LV_PART_MAIN);
    lv_obj_set_style_pad_column(row, UI_LIST_ROW_GAP, LV_PART_MAIN);

    // Default row, the image and label inherit the text color
    lv_obj_set_style_text_color(row, UI_COLOR_TEXT, LV_PART_MAIN);

    // Selected row
    lv_obj_set_style_bg_color(row, UI_COLOR_SELECT_BG, LV_PART_MAIN | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(row, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_CHECKED);
    lv_obj_set_style_text_color(row, UI_COLOR_SELECT_TXT, LV_PART_MAIN | LV_STATE_CHECKED);

    lv_obj_t *label = lv_label_create(row);
    lv_label_set_text(label, text);
    lv_obj_set_flex_grow(label, 1); // Takes all the width the image doesn't use
    lv_label_set_long_mode(label, LV_LABEL_LONG_MODE_DOTS);

    if (icon != NULL) {
        lv_obj_t *image = lv_image_create(row);
        lv_image_set_src(image, icon);
    }

    if (state->selected < 0) {
        state->selected = 0;
        ui_list_set_row_selected(row, true);
    }

    lv_obj_update_layout(list); // The effect needs the row's final position
    ui_list_apply_scroll_effect(list);
}

static void ui_list_move(lv_obj_t *list, int32_t step) {
    ui_list_t *state = lv_obj_get_user_data(list);
    int32_t count = (int32_t)lv_obj_get_child_count(list);

    if (count == 0) {
        return;
    }

    int32_t next = state->selected + step;

#if UI_LIST_WRAP
    next = ((next % count) + count) % count;
#else
    next = LV_CLAMP(0, next, count - 1);
#endif

    if (next == state->selected) {
        return;
    }

    ui_list_set_row_selected(lv_obj_get_child(list, state->selected), false);

    lv_obj_t *row = lv_obj_get_child(list, next);
    ui_list_set_row_selected(row, true);
    state->selected = next;

    lv_obj_scroll_to_view(row, LV_ANIM_ON);
}


static int32_t ui_list_get_selected(lv_obj_t *list) {
    ui_list_t *state = lv_obj_get_user_data(list);
    return state->selected;
}

static void ui_list_delete_cb(lv_event_t *e) {
    lv_obj_t *list = lv_event_get_current_target_obj(e);
    lv_free(lv_obj_get_user_data(list));
}

static void ui_list_scroll_cb(lv_event_t *e) {
    ui_list_apply_scroll_effect(lv_event_get_current_target_obj(e));
}

/* -- Runs on every frame of a scroll. -- */
static void ui_list_apply_scroll_effect(lv_obj_t *list) {
    lv_area_t list_area;
    lv_obj_get_coords(list, &list_area);

    int32_t center_y = list_area.y1 + (lv_area_get_height(&list_area) / 2);
    int32_t max_distance = lv_area_get_height(&list_area) / 2;
    uint32_t count = lv_obj_get_child_count(list);

    for (uint32_t i = 0; i < count; i++) {
        lv_obj_t *row = lv_obj_get_child(list, (int32_t)i);

        lv_area_t row_area;
        lv_obj_get_coords(row, &row_area);

        int32_t row_center_y = row_area.y1 + (lv_area_get_height(&row_area) / 2);
        int32_t distance = LV_ABS(row_center_y - center_y);
        distance = LV_MIN(distance, max_distance);

        int32_t offset = (distance * UI_LIST_EFFECT_MAX_PX) / max_distance;
        lv_obj_set_style_translate_x(row, offset, LV_PART_MAIN);
    }
}

/* -- Style changes for the selected row come from the LV_STATE_CHECKED styles
in ui_list_add_item(). Long text only scrolls while its row is selected. -- */
static void ui_list_set_row_selected(lv_obj_t *row, bool selected) {
    lv_obj_set_state(row, LV_STATE_CHECKED, selected);

    lv_obj_t *label = lv_obj_get_child(row, UI_ROW_LABEL_INDEX);
    lv_label_set_long_mode(label, selected ? LV_LABEL_LONG_MODE_SCROLL_CIRCULAR
                                           : LV_LABEL_LONG_MODE_DOTS);
}
