// MATCH: exact
// Oracle function at virtual address 0x004da3c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern char DAT_005beb92;
extern char DAT_005beb96;
extern int page_choice_3;
extern unsigned char DAT_0069ec14;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern unsigned char *manager_names;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * driver_name(int param_1);
int draw_coloured_panel_text(unsigned int param_1, int param_2, int param_3, unsigned char param_4);
char * trim_name(char *param_1, char *param_2);
unsigned char * money_text(unsigned int param_1);
int sprintf();

void FUN_004da3c0(int param_1)
{
    struct frame {
        char *slot23;
        char *slot22;
        char *slot21;
        char *slot20;
        char *slot19;
        char *slot18;
        char *slot17;
        char *slot16;
        char *slot15;
        char *slot14;
        char *slot13;
        char *slot12;
        char *slot11;
        char *slot10;
        char *slot9;
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int row;
        unsigned char short_name[32];
        int line;
        unsigned int x;
        char text[252];
        int base;
    } f;

    f.x = 0x78;
    f.line = 0x7c;
    LoadStringA(app_instance, 0xc09, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    sprintf(f.text, f.slot0);
    draw_text(f.text, 0x78, 0x57, 0);
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    f.slot1 = &text_buffer;
    sprintf(f.text, f.slot1, trim_name((&manager_names)[teams[param_1].manager],
        f.short_name));
    draw_text(f.text, 0x78, f.line, 0);
    f.line = f.line + 0x10;
    if (*(int *)(&DAT_005beb96 + page_choice_3 * 0x2a + param_1 * 0xb7c) == 0) {
        LoadStringA(app_instance, 0xc08, &text_buffer, 0xff);
        f.slot2 = &text_buffer;
        draw_text(f.slot2, 0x78, 100, 0);
        f.line = f.line + 0x10;
        LoadStringA(app_instance, 0xc0a, &text_buffer, 0xff);
        f.slot3 = &text_buffer;
        draw_text(f.slot3, 0x78, f.line, 0);
        LoadStringA(app_instance, 0xc0b, &text_buffer, 0xff);
        f.slot4 = &text_buffer;
        sprintf(f.text, f.slot4, driver_name(*(unsigned int *)(&DAT_005beb92 + (&page_choice_3)[0] * 0x2a + param_1 * 0xb7c)));
        f.line = f.line + 0x10;
        draw_text(f.text, 0x78, f.line, 0);
        f.line = f.line + 0x10;
        LoadStringA(app_instance, 0xc0d, &text_buffer, 0xff);
        f.slot5 = &text_buffer;
        draw_text(f.slot5, 0x78, f.line, 0);
        f.line = f.line + 0x10;
        LoadStringA(app_instance, 0xc0e, &text_buffer, 0xff);
        f.slot6 = &text_buffer;
        draw_text(f.slot6, 0x78, f.line, 0);
        f.line = f.line + 0x10;
        LoadStringA(app_instance, 0xc14, &text_buffer, 0xff);
        f.slot7 = &text_buffer;
        draw_text(f.slot7, 0x78, f.line, 0);
    }
    else if (*(int *)(&DAT_005beb92 + page_choice_3 * 0x2a + param_1 * 0xb7c) == 0x14) {
        LoadStringA(app_instance, 0x2292, &text_buffer, 0xff);
        f.slot8 = &text_buffer;
        draw_text(f.slot8, 0x78, 100, 0);
        f.line = f.line + 0xf;
        LoadStringA(app_instance, 0x2293, &text_buffer, 0xff);
        f.slot9 = &text_buffer;
        draw_text(f.slot9, 0x78, f.line, 0);
        f.line = f.line + 0xf;
        LoadStringA(app_instance, 0x2294, &text_buffer, 0xff);
        f.slot10 = &text_buffer;
        draw_text(f.slot10, 0x78, f.line, 0);
        f.line = f.line + 0x19;
        LoadStringA(app_instance, 0x6b, &text_buffer, 0xff);
        f.slot11 = &text_buffer;
        draw_text(f.slot11, 0x78, f.line, 0);
        f.base = f.line;
        f.line = f.line + 0xf;
        LoadStringA(app_instance, 0x6c, &text_buffer, 0xff);
        f.slot12 = &text_buffer;
        draw_text(f.slot12, 0x78, f.line, 0);
        f.line = f.line + 0xf;
        LoadStringA(app_instance, 0x133, &text_buffer, 0xff);
        f.slot13 = &text_buffer;
        draw_text(f.slot13, 0x78, f.line, 0);
        for (f.row = 3; f.row < 6; f.row = f.row + 1) {
            LoadStringA(app_instance, 0x2237, &text_buffer, 0xff);
            f.slot14 = &text_buffer;
            draw_text(f.slot14, 0xdc, (f.row - 3) * 15 + f.base, 0);
            if (((&DAT_0069ec14)[player_team * 0xe78 + f.row * 4] & 2) == 2) {
                LoadStringA(app_instance, 0x2238, &text_buffer, 0xff);
                f.slot15 = &text_buffer;
                draw_text(f.slot15, 300, (f.row - 3) * 15 + f.base, 0);
            }
            if (((&DAT_0069ec14)[player_team * 0xe78 + f.row * 4] & 4) == 4) {
                LoadStringA(app_instance, 0x2239, &text_buffer, 0xff);
                f.slot16 = &text_buffer;
                draw_text(f.slot16, 0x15e, (f.row - 3) * 15 + f.base, 0);
            }
        }
        f.line = f.line + 0x10;
        LoadStringA(app_instance, 0xc14, &text_buffer, 0xff);
        f.slot17 = &text_buffer;
        draw_text(f.slot17, 0x78, f.line, 0);
    }
    else {
        LoadStringA(app_instance, 0xc08, &text_buffer, 0xff);
        f.slot18 = &text_buffer;
        draw_text(f.slot18, 0x78, 100, 0);
        LoadStringA(app_instance, 0xc11, &text_buffer, 0xff);
        f.slot19 = &text_buffer;
        sprintf(f.text, f.slot19, money_text(*(unsigned int *)(&DAT_005beb96 + page_choice_3 * 0x2a + param_1 * 0xb7c)));
        f.line = f.line + 0x10;
        draw_text(f.text, f.x, f.line, 0);
        LoadStringA(app_instance, 0xc12, &text_buffer, 0xff);
        f.slot20 = &text_buffer;
        sprintf(f.text, f.slot20, driver_name(*(unsigned int *)(&DAT_005beb92 + page_choice_3 * 0x2a + param_1 * 0xb7c)));
        f.line = f.line + 0x10;
        draw_text(f.text, f.x, f.line, 0);
        f.line = f.line + 0x10;
        LoadStringA(app_instance, 0xc14, &text_buffer, 0xff);
        f.slot21 = &text_buffer;
        draw_text(f.slot21, 0x78, f.line, 0);
    }
    f.line = f.line - 0x10;
    LoadStringA(app_instance, 0xa18, &text_buffer, 0xff);
    f.slot22 = &text_buffer;
    draw_coloured_panel_text(f.slot22, 0x122, f.line + 0x20, 0xb);
    text_colour = 0xb;
    LoadStringA(app_instance, 0xa18, &text_buffer, 0xff);
    f.slot23 = &text_buffer;
    draw_text(f.slot23, 0x122, f.line + 0x32, 0);
}
