// MATCH: exact
// Oracle function at virtual address 0x00459110.

#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int large_buttons;
extern unsigned char developer_mode;
extern char research_line_names[];
extern int draw_text();
extern int text_width();
extern int draw_picture();
extern int draw_page_background();
extern int draw_car_name_button();
extern int draw_driver_aid();
extern int draw_chassis_weight();
extern int draw_page_title();
extern int draw_bar();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_driver_aids_page(void)
{
    int m = 0;
    int width_9;
    int old_colour_9;
    int local_8;
    int font_9 = 0;
    char text[12];
    int local_9[9] = {0x87, 0x12c, 0x1d1, 0x87, 0x12c, 0x1d1, 0x87, 0x12c, 0x1d1};
    int line_progress_d;
    int line_progress_4;
    struct {
        char text_3;
        char local_43;
        char pad_2[2];
    } the_record;
    int value_n;
    int control_n;
    int i;
    int line_progress_k;
    int line_progress;
    char picture_2;
    int local_1[10] = {0x78, 0x78, 0x78, 0xd7, 0xd7, 0xd7, 0x136, 0x136, 0x136, 0};
    int text_8;
    int format_2;

    the_record.text_3 = 0;
    the_record.local_43 = 0;
    draw_page_background(0xa);
    draw_page_title();
    text_colour = 0xe0;
    draw_chassis_weight(page_choice_1, page_choice_2, 0xf, 0x31, 0);
    control_n = 5;
    for (; m < 9; m++) {
        text_colour = 0xb;
        local_8 = local_9[m] + 0x1e;
        draw_text(*(int *)(research_line_names + m * 4), local_8 - (text_width(*(int *)(research_line_names + m * 4), 0) >> 1), local_1[m] - 0x12, 0);
        if (player_team == page_choice_1 || developer_mode != 0 || page_context == 6) {
            value_n = teams[page_choice_1].line_progress[m];
            LoadStringA(app_instance, 0x23a4, (int)text_buffer, 0xff);
            format_2 = (int)text_buffer;
            sprintf((int)text, format_2, value_n / 0xa);
        }
        else {
            strcpy((int)text, "???");
            value_n = 0x64;
            i = local_1[m] + 0x2f;
            line_progress_d = teams[page_choice_1].line_progress[m];
            line_progress_4 = teams[player_team].line_progress[m];
            if (line_progress_4 == line_progress_d) {
                the_record.text_3 = 0x3d;
            }
            else {
                if (line_progress_4 < line_progress_d) {
                    the_record.text_3 = 0x2b;
                }
                else {
                    if (line_progress_4 > line_progress_d) {
                        the_record.text_3 = 0x2d;
                    }
                }
            }
            width_9 = text_width((int)&the_record.text_3, font_9);
            old_colour_9 = text_colour;
            text_colour = 0xa;
            draw_text((int)&the_record.text_3, (local_8 - 0x28 - (width_9 + 2)) + 1, i, font_9);
            draw_text((int)&the_record.text_3, local_8 + 0x2b, i, font_9);
            text_colour = 0xe0;
            draw_text((int)&the_record.text_3, local_8 - 0x28 - (width_9 + 2), i - 1, font_9);
            draw_text((int)&the_record.text_3, local_8 + 0x2a, i - 1, font_9);
            text_colour = (char)old_colour_9;
        }
        draw_bar(local_8 - 0x24, local_1[m] + 0x2f, 0x46, 0xc, value_n, 0x64, 4);
        draw_text((int)text, local_8 - (text_width((int)text, 0) >> 1), local_1[m] + 0x2e, 0);
        draw_driver_aid(m, 0);
        if (page_context == 6) {
            line_progress_k = teams[page_choice_1].line_progress[m];
            line_progress = teams[player_team].line_progress[m];
            if (line_progress < line_progress_k) {
                picture_2 = 0;
            }
            else {
                if (line_progress > line_progress_k) {
                    picture_2 = 1;
                }
                else {
                    picture_2 = 2;
                }
            }
            draw_picture(picture_2, page_controls[control_n].left + 0x46, page_controls[control_n].top + 0x2d, 0x10, 0x10, large_buttons + 0x9060);
            control_n++;
        }
    }
    if (page_context != 6) {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x1a21, (int)text_buffer, 0xff);
        text_8 = (int)text_buffer;
        draw_text(text_8, 0xf5, 0x184, 0);
    }
    if (page_context != 6) {
        draw_car_name_button(0);
    }
}
