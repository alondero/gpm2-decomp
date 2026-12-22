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
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int draw_money(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void draw_facilities_page(void)
{
    struct {
        int old_id;
        char *loop_string;
        char *string6;
        char *string5;
        char *string4;
        char *string3;
        char *string2;
        char *string1;
        int row;
        int state;
        int y;
        int width;
        int xbase[6];
        int ybase[6];
        UINT id;
    } f;

    f.row = 0;
    f.id = 0x1cca;
    f.ybase[0] = 0x220;
    f.ybase[1] = 0x1d5;
    f.ybase[2] = 0x1d0;
    f.ybase[3] = 0x1cc;
    f.ybase[4] = 0x213;
    f.ybase[5] = 0x21f;
    f.xbase[0] = 0x95;
    f.xbase[1] = 0xd9;
    f.xbase[2] = 0x89;
    f.xbase[3] = 0x122;
    f.xbase[4] = 0x14c;
    f.xbase[5] = 0x55;
    draw_page_background(0x42);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b0d, &text_buffer, 0xff);
    f.string1 = &text_buffer;
    f.width = draw_text(f.string1, 0x1e, 0x35, 4);
    LoadStringA(app_instance, 0x1cd4, &text_buffer, 0xff);
    f.string2 = &text_buffer;
    draw_text(f.string2, f.width + 8, 0x35, 6);
    f.y = 0x38;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1f0f, &text_buffer, 0xff);
    f.string3 = &text_buffer;
    draw_centred_text(f.string3, 0x10b, f.y, 0);
    LoadStringA(app_instance, 0x1f10, &text_buffer, 0xff);
    f.string4 = &text_buffer;
    draw_centred_text(f.string4, 0x14f, f.y, 0);
    LoadStringA(app_instance, 0x1f11, &text_buffer, 0xff);
    f.string5 = &text_buffer;
    draw_centred_text(f.string5, 0x18e, f.y, 0);
    LoadStringA(app_instance, 0x1f14, &text_buffer, 0xff);
    f.string6 = &text_buffer;
    draw_centred_text(f.string6, 0x18e, f.y + 0x10, 0);
    text_colour = 0xb;
    for (; f.row < 6; f.row = f.row + 1) {
        f.y = f.row * 0x14 + 0x5c;
        f.old_id = f.id;
        f.id = f.id + 1;
        LoadStringA(app_instance, f.old_id, &text_buffer, 0xff);
        f.loop_string = &text_buffer;
        draw_text(f.loop_string, 0x23, f.y, 0);
        draw_money(&DAT_00717a40, *(unsigned int *)(&DAT_00717680 + f.row * 4), 0xf0, f.y, 0);
        draw_money(&DAT_00717a44, *(unsigned int *)(&DAT_00717698 + f.row * 4), 0x136, f.y, 0);
        draw_money(&DAT_00717a48, *(unsigned int *)(&DAT_007176b0 + f.row * 4), 0x17c, f.y, 0);
        f.state = (unsigned int)teams[player_team].facility_state[f.row];
        if (f.state == 1) {
            draw_picture(0, 0xd2, f.row * 0x14 + 0x5c, 0x14, 0x14, graphics_buffer + 0xc60c);
        }
        if (teams[player_team].facility_state[f.row] == 2) {
            f.state = f.row * 2 + 1;
        }
        else if (teams[player_team].facility_state[f.row] == 1) {
            f.state = f.row * 2;
        }
        else {
            f.state = -1;
        }
        if (f.state >= 0) {
            draw_picture(f.state, f.ybase[f.row], f.xbase[f.row], 0x41, 0x41, graphics_buffer);
        }
    }
}
