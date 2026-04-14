#include "app.h"

#include <lvgl.h>
#include <math.h>
#include <stdio.h>
#include <time.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>

#include "ui.h"

#define UPDATE_INTERVAL_MS 1000
#define PI 3.14159265
#define SPEED_MAX 25
#define SPEED_STEPS 36
#define COUNT_MAX 255

void update_values_cb(lv_timer_t* timer) {
    app_t* app = (app_t*)lv_timer_get_user_data(timer);
    uint8_t speed_value;
    uint8_t soc_value;
    time_t now = time(NULL);
    struct tm* tm_now = localtime(&now);

    if (tm_now != NULL) {
        snprintf(app->time_str, sizeof(app->time_str), "Time: %02d:%02d", tm_now->tm_hour, tm_now->tm_min);
        lv_label_set_text(app->time_label, app->time_str);
    }

    // Simulate speed changes using a cosine function for smooth oscillation between 0 and SPEED_MAX
    float x = ((app->count % SPEED_STEPS) * (2 * PI / SPEED_STEPS)) + PI;
    speed_value = (uint8_t)((cos(x) * SPEED_MAX / 2) + SPEED_MAX / 2);
    snprintf(app->speed_str, sizeof(app->speed_str), "%02d", speed_value);
    lv_label_set_text(app->speed_value_label, app->speed_str);
    lv_arc_set_value(app->speed_arc, speed_value);

    // Simulate SOC decreasing from 100% to 0% as count increases
    soc_value = 100 - ((uint32_t)app->count * 100 / COUNT_MAX);  // SOC simulation
    snprintf(app->soc_str, sizeof(app->soc_str), "SOC: %02d%c", soc_value, '%');
    lv_arc_set_value(app->soc_arc, soc_value);
    lv_label_set_text(app->soc_label, app->soc_str);

    // Change SOC arc and battery image color based on SOC value
    update_soc_color(app, soc_value);

    app->count++;
}

void app_start(app_t* app) {
    lv_timer_handler();
    lv_timer_create(update_values_cb, UPDATE_INTERVAL_MS, app);
}