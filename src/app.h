#ifndef APP_H_
#define APP_H_

#include <lvgl.h>
#include <stdint.h>

typedef struct {
    lv_obj_t* speed_text_label;
    lv_obj_t* speed_value_label;
    lv_obj_t* speed_scale;
    lv_obj_t* speed_arc;
    lv_obj_t* kmh_label;
    lv_obj_t* time_label;
    lv_obj_t* soc_label;
    lv_obj_t* soc_arc;
    lv_obj_t* img_battery;
    uint8_t count;

    char time_str[20];
    char speed_str[20];
    char soc_str[20];
} app_t;

void update_values_cb(lv_timer_t* timer);
void app_start(app_t* app);

#endif /* APP_H_ */