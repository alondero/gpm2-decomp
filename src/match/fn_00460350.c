// MATCH: exact
// Oracle function at virtual address 0x00460350.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned char DAT_00717680;
extern unsigned char DAT_00717698;
extern unsigned char DAT_007176b0;
extern unsigned char DAT_00717a40;
extern unsigned char DAT_00717a44;
extern unsigned char DAT_00717a48;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);

void draw_facilities_page(void)
{
    int old_id_5;
    char *the_loop_string;
    char *the_string6;
    char *the_string5;
    char *the_string4;
    char *the_string3;
    char *the_string2;
    char *the_string1;
    int row_3;
    int state_3;
    int b;
    int width_k;
    int the_xbase[6];
    int the_ybase[6];
    UINT the_id;

    row_3 = 0;
    the_id = 0x1cca;
    the_ybase[0] = 0x220;
    the_ybase[1] = 0x1d5;
    the_ybase[2] = 0x1d0;
    the_ybase[3] = 0x1cc;
    the_ybase[4] = 0x213;
    the_ybase[5] = 0x21f;
    the_xbase[0] = 0x95;
    the_xbase[1] = 0xd9;
    the_xbase[2] = 0x89;
    the_xbase[3] = 0x122;
    the_xbase[4] = 0x14c;
    the_xbase[5] = 0x55;
    draw_page_background(0x42);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b0d, &text_buffer, 0xff);
    the_string1 = &text_buffer;
    width_k = draw_text(the_string1, 0x1e, 0x35, 4);
    LoadStringA(app_instance, 0x1cd4, &text_buffer, 0xff);
    the_string2 = &text_buffer;
    draw_text(the_string2, width_k + 8, 0x35, 6);
    b = 0x38;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1f0f, &text_buffer, 0xff);
    the_string3 = &text_buffer;
    draw_centred_text(the_string3, 0x10b, b, 0);
    LoadStringA(app_instance, 0x1f10, &text_buffer, 0xff);
    the_string4 = &text_buffer;
    draw_centred_text(the_string4, 0x14f, b, 0);
    LoadStringA(app_instance, 0x1f11, &text_buffer, 0xff);
    the_string5 = &text_buffer;
    draw_centred_text(the_string5, 0x18e, b, 0);
    LoadStringA(app_instance, 0x1f14, &text_buffer, 0xff);
    the_string6 = &text_buffer;
    draw_centred_text(the_string6, 0x18e, b + 0x10, 0);
    text_colour = 0xb;
    for (; row_3 < 6; row_3 = row_3 + 1) {
        b = row_3 * 0x14 + 0x5c;
        old_id_5 = the_id;
        the_id = the_id + 1;
        LoadStringA(app_instance, old_id_5, &text_buffer, 0xff);
        the_loop_string = &text_buffer;
        draw_text(the_loop_string, 0x23, b, 0);
        draw_money(&DAT_00717a40, *(unsigned int *)(&DAT_00717680 + row_3 * 4), 0xf0, b, 0);
        draw_money(&DAT_00717a44, *(unsigned int *)(&DAT_00717698 + row_3 * 4), 0x136, b, 0);
        draw_money(&DAT_00717a48, *(unsigned int *)(&DAT_007176b0 + row_3 * 4), 0x17c, b, 0);
        state_3 = (unsigned int)teams[player_team].facility_state[row_3];
        if (state_3 == 1) {
            draw_picture(0, 0xd2, row_3 * 0x14 + 0x5c, 0x14, 0x14, graphics_buffer + 0xc60c);
        }
        if (teams[player_team].facility_state[row_3] == 2) {
            state_3 = row_3 * 2 + 1;
        }
        else if (teams[player_team].facility_state[row_3] == 1) {
            state_3 = row_3 * 2;
        }
        else {
            state_3 = -1;
        }
        if (state_3 >= 0) {
            draw_picture(state_3, the_ybase[row_3], the_xbase[row_3], 0x41, 0x41, graphics_buffer);
        }
    }
}
