#include "ui.h"

#include <stdio.h>
#include <zephyr/drivers/display.h>

#include "app.h"

#define GAUGE_MAX 40
#define BACKROUND_COLOR lv_color_hex(0x070719)

LV_IMG_DECLARE(battery);

void create_gauge(app_t* app) {
    app->speed_scale = lv_scale_create(lv_screen_active());
    lv_scale_set_mode(app->speed_scale, LV_SCALE_MODE_ROUND_INNER);
    lv_scale_set_range(app->speed_scale, 0, GAUGE_MAX);
    lv_scale_set_angle_range(app->speed_scale, 270);
    lv_scale_set_rotation(app->speed_scale, 135);
    lv_obj_set_size(app->speed_scale, 180, 180);
    lv_obj_center(app->speed_scale);
    lv_scale_set_total_tick_count(app->speed_scale, 41);
    lv_scale_set_major_tick_every(app->speed_scale, 10);

    // White ticks and numbers, with different widths for main, items, and indicator parts
    lv_obj_set_style_line_color(app->speed_scale, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_line_color(app->speed_scale, lv_color_white(), LV_PART_ITEMS);
    lv_obj_set_style_line_width(app->speed_scale, 1, LV_PART_ITEMS);
    lv_obj_set_style_line_color(app->speed_scale, lv_color_white(), LV_PART_INDICATOR);
    lv_obj_set_style_line_width(app->speed_scale, 3, LV_PART_INDICATOR);
    lv_obj_set_style_min_height(app->speed_scale, 10, LV_PART_INDICATOR);

    // Speed arc with grey background and cyan indicator
    app->speed_arc = lv_arc_create(lv_screen_active());
    lv_obj_set_size(app->speed_arc, 200, 200);
    lv_arc_set_range(app->speed_arc, 0, GAUGE_MAX);
    lv_arc_set_bg_angles(app->speed_arc, 135, 45);
    lv_obj_center(app->speed_arc);
    lv_obj_remove_style(app->speed_arc, NULL, LV_PART_KNOB);

    lv_obj_set_style_arc_color(app->speed_arc, lv_palette_darken(LV_PALETTE_GREY, 3), LV_PART_MAIN);
    lv_obj_set_style_arc_width(app->speed_arc, 10, LV_PART_MAIN);
    lv_obj_set_style_arc_color(app->speed_arc, lv_palette_main(LV_PALETTE_CYAN), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(app->speed_arc, 10, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(app->speed_arc, false, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(app->speed_arc, false, LV_PART_MAIN);

    // Speed text labels
    app->speed_text_label = lv_label_create(lv_screen_active());
    lv_label_set_text(app->speed_text_label, "Speed");
    lv_obj_align(app->speed_text_label, LV_ALIGN_CENTER, 0, -45);
    lv_obj_set_style_text_font(app->speed_text_label, &lv_font_montserrat_12, 0);
    app->speed_value_label = lv_label_create(lv_screen_active());
    snprintf(app->speed_str, sizeof(app->speed_str), "%02d", 0);
    lv_label_set_text(app->speed_value_label, app->speed_str);
    lv_obj_align(app->speed_value_label, LV_ALIGN_CENTER, 0, -13);
    lv_obj_set_style_text_font(app->speed_value_label, &lv_font_montserrat_48, 0);
    app->kmh_label = lv_label_create(lv_screen_active());
    lv_label_set_text(app->kmh_label, "km/h");
    lv_obj_align(app->kmh_label, LV_ALIGN_CENTER, 0, 15);
    lv_obj_set_style_text_font(app->kmh_label, &lv_font_montserrat_10, 0);

    // SOC arc with green indicator and dark green background
    app->soc_arc = lv_arc_create(lv_screen_active());
    lv_arc_set_mode(app->soc_arc, LV_ARC_MODE_REVERSE);
    lv_obj_set_size(app->soc_arc, 180, 180);
    lv_arc_set_range(app->soc_arc, 0, 100);
    lv_arc_set_bg_angles(app->soc_arc, 55, 125);
    lv_arc_set_angles(app->soc_arc, 55, 125);
    lv_obj_center(app->soc_arc);
    lv_obj_remove_style(app->soc_arc, NULL, LV_PART_KNOB);

    lv_obj_set_style_arc_color(app->soc_arc, lv_palette_main(LV_PALETTE_GREEN), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(app->soc_arc, 4, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(app->soc_arc, lv_palette_darken(LV_PALETTE_GREEN, 4), LV_PART_MAIN);
    lv_obj_set_style_arc_width(app->soc_arc, 4, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(app->soc_arc, false, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(app->soc_arc, false, LV_PART_MAIN);

    app->img_battery = lv_image_create(lv_screen_active());
    lv_image_set_src(app->img_battery, &battery);
    lv_obj_align(app->img_battery, LV_ALIGN_BOTTOM_MID, 0, -40);
    lv_obj_set_style_img_recolor(app->img_battery, lv_palette_main(LV_PALETTE_GREEN), LV_PART_MAIN);
    lv_obj_set_style_img_recolor_opa(app->img_battery, LV_OPA_COVER, LV_PART_MAIN);
}

void ui_init(app_t* app) {
    const struct device* display_dev;
    int ret;

    display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
    if (!device_is_ready(display_dev)) {
        return;
    }
    lv_obj_set_style_text_color(lv_screen_active(), lv_color_white(), 0);
    lv_obj_set_style_bg_color(lv_screen_active(), BACKROUND_COLOR, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(lv_screen_active(), LV_OPA_COVER, LV_PART_MAIN);

    // Create time label
    app->time_label = lv_label_create(lv_screen_active());
    lv_label_set_text(app->time_label, "Time: --:--");
    lv_obj_align(app->time_label, LV_ALIGN_TOP_LEFT, 10, 10);

    // Speed gauge
    create_gauge(app);

    // Create SOC label
    app->soc_label = lv_label_create(lv_screen_active());
    lv_label_set_text(app->soc_label, "SOC: --%");
    lv_obj_align(app->soc_label, LV_ALIGN_BOTTOM_MID, 0, -10);

    ret = display_blanking_off(display_dev);
    if (ret < 0 && ret != -ENOSYS) {
        return;
    }
}

void update_soc_color(app_t* app, uint8_t soc_value) {
    if (soc_value <= 20) {
        lv_obj_set_style_arc_color(app->soc_arc, lv_color_hex(0x600000), LV_PART_MAIN);
        lv_obj_set_style_arc_color(app->soc_arc, lv_palette_main(LV_PALETTE_RED), LV_PART_INDICATOR);
        lv_obj_set_style_img_recolor(app->img_battery, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN);
    } else if (soc_value <= 50) {
        lv_obj_set_style_arc_color(app->soc_arc, lv_palette_darken(LV_PALETTE_YELLOW, 4), LV_PART_MAIN);
        lv_obj_set_style_arc_color(app->soc_arc, lv_palette_darken(LV_PALETTE_YELLOW, 1), LV_PART_INDICATOR);
        lv_obj_set_style_img_recolor(app->img_battery, lv_palette_darken(LV_PALETTE_YELLOW, 1), LV_PART_MAIN);
    } else {
        lv_obj_set_style_arc_color(app->soc_arc, lv_palette_darken(LV_PALETTE_GREEN, 4), LV_PART_MAIN);
        lv_obj_set_style_arc_color(app->soc_arc, lv_palette_main(LV_PALETTE_GREEN), LV_PART_INDICATOR);
        lv_obj_set_style_img_recolor(app->img_battery, lv_palette_main(LV_PALETTE_GREEN), LV_PART_MAIN);
    }
}