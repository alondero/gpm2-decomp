// MATCH: exact
// Oracle function at virtual address 0x00477fe0.

#include "team.h"

extern char DAT_0069eea0[];
extern char DAT_0069eeb8[];
extern char DAT_0069eed0[];
extern char DAT_0069f05a[];
extern char DAT_0069f0c6[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int page_button_pictures;
extern int app_instance;
extern char DAT_00715fa8[];
extern char DAT_00715fbc[];
extern int short_rating_bars;
extern int draw_text();
extern int draw_picture();
extern int draw_page_background();
extern int draw_department_bar();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_research_projects_page(void)
{
    int text_7;
    int local_9;
    int d;
    int text;
    int f;
    int local_8;
    int text_8;
    int text_b;
    int text_2;
    int local_13;
    int c;
    int text_c;
    int p;
    int text_e;
    int local_17;
    int the_text;
    int text_5;
    int text_6;
    int text_4;
    int e;
    int text_3;

    d = 0x6b;
    draw_page_background(0x62);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x17ed, (int)text_buffer, 0xff);
    text = (int)text_buffer;
    c = draw_text(text, 0x28, 0x32, 4) + 0xa;
    LoadStringA(app_instance, 0x3afd, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_text(the_text, c, 0x32, 6);
    text_colour = 0x64;
    LoadStringA(app_instance, 0x26c6, (int)text_buffer, 0xff);
    text_2 = (int)text_buffer;
    draw_text(text_2, 0xad, 0x56, 0);
    LoadStringA(app_instance, 0x26c7, (int)text_buffer, 0xff);
    text_b = (int)text_buffer;
    draw_text(text_b, 0x10e, 0x56, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x26be, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    draw_text(text_3, 0x28, 0x46, 0);
    for (f = 0; f < 9; f++) {
        local_13 = teams[player_team].line_progress[f] / 0xa;
        if (local_13 != 0) {
            if (local_13 > 5) {
                draw_text((&short_rating_bars)[4], 0xae, d, 0);
                draw_text(*(int *)(DAT_00715fa8 + local_13 * 4), 0xae, d + 0xe, 0);
            }
            else {
                draw_text(*(int *)(DAT_00715fbc + local_13 * 4), 0xae, d, 0);
            }
        }
        else {
            text_colour = 0xb;
            if (((short *)(DAT_0069eea0 + player_team * 0xe78))[f] != 0 || ((short *)(DAT_0069eeb8 + player_team * 0xe78))[f] != 0 || ((short *)(DAT_0069eed0 + player_team * 0xe78))[f] != 0) {
                LoadStringA(app_instance, 0x3b67, (int)text_buffer, 0xff);
                text_c = (int)text_buffer;
                draw_text(text_c, 0xae, d - 3, 0);
            }
            else {
                LoadStringA(app_instance, 0x26cc, (int)text_buffer, 0xff);
                text_4 = (int)text_buffer;
                draw_text(text_4, 0xae, d + 2, 0);
            }
        }
        c = 0x10e;
        for (p = 0; p < 3; p++) {
            c = p * 0x67 + 0x109;
            local_8 = *(int *)(DAT_0069f0c6 + f * 0xc + player_team * 0xe78 + p * 4);
            local_9 = *(int *)(DAT_0069f05a + f * 0xc + player_team * 0xe78 + p * 4);
            if (local_8 == 0) {
                local_17 = 0;
            }
            else {
                local_17 = (unsigned int)(local_9 * 0x64) / local_8;
            }
            local_17 = *(unsigned int *)&local_17 < 0x64 ? *(unsigned int *)&local_17 : 0x64;
            if (p == 0) {
                text_colour = 0xb;
                if (local_17 == 0) {
                    LoadStringA(app_instance, 0x26c8, (int)text_buffer, 0xff);
                    text_5 = (int)text_buffer;
                    draw_text(text_5, c + 2, d + 2, 0);
                }
                else {
                    if ((unsigned int)local_17 <= 0) {
                        LoadStringA(app_instance, 0x26c9, (int)text_buffer, 0xff);
                        text_e = (int)text_buffer;
                        draw_text(text_e, c + 2, d + 2, 0);
                    }
                    else {
                        local_17 = (unsigned int)local_17 / 0xa;
                    }
                }
            }
            else {
                local_17 = (unsigned int)local_17 / 0xa;
            }
            for (e = 0; local_17 / 2 > e; e++) {
                draw_picture(p + 1, c, d, 0x14, 0x14, page_button_pictures);
                c += 0x14;
            }
            if ((local_17 & 1) != 0) {
                draw_picture(p + 4, c, d, 0x14, 0x14, page_button_pictures);
            }
        }
        d += 0x20;
    }
    draw_department_bar(0, 0xc3, 0x1ab, 0, 0);
    draw_department_bar(2, 0x13b, 0x1ab, 0, 0);
    draw_department_bar(1, 0x1b3, 0x1ab, 0, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1c53, (int)text_buffer, 0xff);
    text_6 = (int)text_buffer;
    draw_text(text_6, 0xc3, 0x19b, 0);
    LoadStringA(app_instance, 0x1c55, (int)text_buffer, 0xff);
    text_7 = (int)text_buffer;
    draw_text(text_7, 0x13b, 0x19b, 0);
    LoadStringA(app_instance, 0x1c54, (int)text_buffer, 0xff);
    text_8 = (int)text_buffer;
    draw_text(text_8, 0x1b3, 0x19b, 0);
}
