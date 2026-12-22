// MATCH: exact
// Oracle function at virtual address 0x00525f40.

#include "control.h"
#include "car.h"
#include "team.h"

extern char text_buffer[];
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern int draw_text();
extern int driver_name();
extern int draw_picture();
extern int draw_half_size_picture();
extern int draw_page_background();
extern int draw_aligned_text();
extern int draw_view_car();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_tv_coverage_page(void)
{
    int count_k;
    int car_8;
    int text_6;
    int local_3c;
    int local_1;
    int other_name;
    int d;
    int text_2;
    int text_7;
    int the_text;
    int c;
    int text_4;
    int count_l;
    int text_5;
    int the_team;
    int picture_4;
    int driver_2;
    int the_other_team;
    int text_3;
    int local_14;

    draw_page_background(0x65);
    LoadStringA(app_instance, 0x233f, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_aligned_text(the_text, 0xb, 0x16, 0xa, 0, 0);
    LoadStringA(app_instance, 0x233f, (int)text_buffer, 0xff);
    text_2 = (int)text_buffer;
    draw_aligned_text(text_2, 9, 0x14, 0xdc, 0, 0);
    the_team = 0xd;
    count_k = 0;
    for (the_other_team = 0; the_other_team < the_team; the_other_team++) {
        if (teams[the_other_team].control != 2) {
            if (teams[the_other_team].race_driver[0] >= 0) {
                count_k++;
            }
            if (teams[the_other_team].race_driver[1] >= 0) {
                count_k++;
            }
        }
    }
    count_k = the_team & -2;
    local_14 = the_team * 2;
    count_l = 0;
    text_colour = 0xb;
    for (the_other_team = 0; local_14 > the_other_team; the_other_team++) {
        if (teams[the_other_team >> 1].control != 2) {
            car_8 = teams[the_other_team >> 1].race_driver[the_other_team & 1];
            if (car_8 >= 0) {
                driver_2 = cars[car_8].driver;
                the_team = cars[car_8].team;
                other_name = driver_name(driver_2);
                if (count_l >= count_k) {
                    c = 0x14a;
                }
                else {
                    c = 0x14;
                }
                if (count_l >= count_k) {
                    local_1 = (count_l - count_k) * 0x14;
                }
                else {
                    local_1 = count_l * 0x14;
                }
                draw_half_size_picture(teams[the_other_team >> 1].logo, c, local_1 + 0x57, 0x20, 0x20, graphics_buffer);
                if (count_l >= count_k) {
                    local_3c = (count_l - count_k) * 0x14;
                }
                else {
                    local_3c = count_l * 0x14;
                }
                draw_text(other_name, c + 0x14, local_3c + 0x57, 0);
                count_l++;
            }
        }
    }
    LoadStringA(app_instance, 0x2749, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    draw_text(text_3, 0x14, 0x159, 0);
    for (picture_4 = 0; picture_4 < 3; picture_4++) {
        c = picture_4 * 0x14 + 0x96;
        draw_picture(picture_4, c, 0x3e, 0x14, 0x14, graphics_buffer + 0xa000);
        c = picture_4 * 0x14 + 0x1cc;
        draw_picture(picture_4, c, 0x3e, 0x14, 0x14, graphics_buffer + 0xa000);
        if (picture_4 < 3) {
            d = picture_4 * 0x15 + 0x16b;
            c = 0x14;
            draw_picture(picture_4, c, d, 0x14, 0x14, graphics_buffer + 0xa000);
        }
        LoadStringA(app_instance, picture_4 + 0x206c, (int)text_buffer, 0xff);
        text_4 = (int)text_buffer;
        draw_text(text_4, c + 0x19, d + 2, 0);
    }
    LoadStringA(app_instance, 0x2521, (int)text_buffer, 0xff);
    text_5 = (int)text_buffer;
    draw_text(text_5, page_controls[3].left + 0x1c, page_controls[3].top - 0x14, 0);
    LoadStringA(app_instance, 0x2685, (int)text_buffer, 0xff);
    text_6 = (int)text_buffer;
    draw_text(text_6, page_controls[3].left + 0x1c, page_controls[3].top + 4, 0);
    LoadStringA(app_instance, 0x2686, (int)text_buffer, 0xff);
    text_7 = (int)text_buffer;
    draw_text(text_7, page_controls[4].left + 0x1c, page_controls[4].top + 4, 0);
    draw_view_car(0);
}
