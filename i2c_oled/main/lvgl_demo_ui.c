/*
 * SPDX-FileCopyrightText: 2021-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "lvgl.h"

// void example_lvgl_demo_ui(lv_disp_t *disp)
// {
//     lv_obj_t *scr = lv_disp_get_scr_act(disp);
//     lv_obj_t *label = lv_label_create(scr);
//     lv_label_set_long_mode(label, LV_LABEL_LONG_SCROLL_CIRCULAR); /* Circular scroll */
//     lv_label_set_text(label, "Hello Espressif, Hello LVGL.");
//     lv_disp_set_rotation(disp, LV_DISP_ROT_180);
//     /* Size of the screen (if you use rotation 90 or 270, please set disp->driver->ver_res) */
//     lv_obj_set_width(label, disp->driver->ver_res);
//     lv_obj_align(label, LV_ALIGN_DEFAULT, 10, 0);
// }

void example_lvgl_demo_ui(lv_disp_t *disp)
{
    lv_obj_t *scr = lv_disp_get_scr_act(disp);

    lv_obj_t *label = lv_label_create(scr);

    lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);

    lv_label_set_text(label, "Hello Espressif.");

    // lv_obj_set_width(label, lv_disp_get_ver_res(disp));

    lv_obj_align(label, LV_ALIGN_DEFAULT, 0, 0);
}
