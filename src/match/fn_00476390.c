// MATCH: exact
// Oracle function at virtual address 0x00476390.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00717e48;
extern char DAT_00717e4c;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476ab0(int param_1, int param_2);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_00476390(int param_1, int param_2)
{
    struct {
        int ff;
        int vv;
        int x;
        int width;
        char buffer[152];
    } local_a8;

    restore_area(0x28, param_1 * 0x10 + 0x136, 0x14a, 0x10);
    text_colour = 0xdc;
    local_a8.x = param_1 * 0x10 + 0x136;
    LoadStringA(app_instance, param_1 + 0x17fc, &text_buffer, 0xff);
    local_a8.vv = (int)&text_buffer;
    local_a8.width = draw_text(local_a8.vv, 0x28, local_a8.x, 0);
    text_colour = 0xb;
    sprintf(local_a8.buffer, &DAT_00717e48, FUN_00476ab0((int)player_team, param_1));
    local_a8.width = draw_text(local_a8.buffer, local_a8.width + 6, local_a8.x, 0);
    text_colour = 0xdc;
    local_a8.width = draw_text(&DAT_00717e4c, local_a8.width + 2, local_a8.x, 0);
    LoadStringA(app_instance, 0x17ff, &text_buffer, 0xff);
    local_a8.ff = (int)&text_buffer;
    local_a8.width = draw_text(local_a8.ff, local_a8.width + 6, local_a8.x, 0);
    if (param_2 != 0) {
        show_area(0x28, local_a8.x, 0x14a, 0x10);
    }
}
