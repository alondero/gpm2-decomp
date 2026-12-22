// MATCH: exact
// Oracle function at virtual address 0x004555d0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "team.h"

extern int DAT_0069c994;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00717810;
int draw_text();
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int text_width(int param_1, unsigned int param_2);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int strcpy();

void FUN_004555d0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    struct {
        int cache;
        char text[20];
        int saved;
    } f;

    f.saved = (int)text_colour;
    text_colour = 0xb;
    if (param_5 != 0) {
        LoadStringA(app_instance, 0x3b05, &text_buffer, 0xff);
        f.cache = (int)&text_buffer;
        strcpy(f.text, f.cache);
        draw_text(f.text, param_2 - (text_width(f.text, 0) + 0x19), param_3 + 3, 0);
    }
    if (player_team == DAT_0069c994) {
        switch (param_1) {
        case 0:
            FUN_00476150(param_2 + 2, param_3 + 1, 0x50, 0x10,
                teams[player_team].design.available,
                teams[player_team].design.capacity, 4);
            break;
        case 1:
            FUN_00476150(param_2 + 2, param_3 + 1, 0x50, 0x10,
                teams[player_team].engineering.available,
                teams[player_team].engineering.capacity, 4);
            break;
        case 2:
            FUN_00476150(param_2 + 2, param_3 + 1, 0x50, 0x10,
                teams[player_team].mechanics.available,
                teams[player_team].mechanics.capacity, 4);
            break;
        }
    }
    else {
        FUN_00476150(param_2 + 2, param_3 + 1, 0x50, 0x10, 100, 100, 4);
        draw_centred_text(&DAT_00717810, param_2 + 0x2d, param_3 + 3, 0);
    }
    if (param_4 != 0) {
        show_area(param_2, param_3, 0x55, 0x21);
    }
    text_colour = (unsigned char)f.saved;
}
