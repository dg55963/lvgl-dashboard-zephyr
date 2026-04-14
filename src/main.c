#include <lvgl.h>
#include <stdio.h>
#include <zephyr/kernel.h>

#include "app.h"
#include "ui.h"

int main(void) {
    app_t app;
    app.count = 0;

    ui_init(&app);
    app_start(&app);

    while (1) {
        lv_timer_handler();
        k_sleep(K_MSEC(10));
    }
}
