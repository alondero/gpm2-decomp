// MATCH: exact
// Oracle function at virtual address 0x00485790.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "car.h"
#include "team.h"

extern unsigned char session_type;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern unsigned int _DAT_00645fcc;
int draw_text();
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
unsigned char * driver_name(int param_1);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_00527180(int param_1);
int sprintf();

void FUN_00485790(void)
{
    struct frame {
        char *slot2;
        char *slot1;
        char *slot0;
        int y;
        int height;
        int x;
        int width;
        char local_68 [100];
    } f;

    f.width = 0x6e;
    f.height = 0x44;
    f.x = (int)cars[_DAT_00645fcc].x + 0x14;
    f.y = (int)cars[_DAT_00645fcc].y + 0x14;
    if (f.x + f.width >= 0x27f) {
        f.x = 0x27f - f.width;
    }
    if (f.y + f.height >= 0x19a) {
        f.y = 0x19a - f.height;
    }
    if (session_type != 5) {
        f.height = f.height - 0x10;
    }
    FUN_00409ad0(f.x, f.y, f.width, f.height, 0x700);
    FUN_00407de0(f.x, f.y, f.x + f.width, f.y + f.height, 10, 10, 0);
    f.x = f.x + 3;
    if (teams[cars[_DAT_00645fcc].team].control == 1) {
        text_colour = 0x19;
    }
    else {
        text_colour = 0xa;
    }
    if (teams[cars[_DAT_00645fcc].team].control == 1) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    f.y = f.y + 3;
    draw_text(driver_name((int)cars[_DAT_00645fcc].driver), f.x, f.y, 0);
    f.y = f.y + 0x10;
    draw_text(&team_names +
        (unsigned int)teams[cars[_DAT_00645fcc].team].name * 0x14,
        f.x, f.y, 0);
    LoadStringA(app_instance, 0x25e6, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    sprintf(f.local_68, f.slot0, FUN_00527180(_DAT_00645fcc));
    f.y = f.y + 0x10;
    draw_text(f.local_68, f.x, f.y, 0);
    if (session_type == 5) {
        if (((cars[_DAT_00645fcc].state == 0x84) ||
            (cars[_DAT_00645fcc].state == 0x85)) ||
            (cars[_DAT_00645fcc].state == 0x86)) {
            LoadStringA(app_instance, 0x3b99, &text_buffer, 0xff);
            f.slot1 = &text_buffer;
            sprintf(f.local_68, f.slot1);
        }
        else {
            LoadStringA(app_instance, 0x25e7, &text_buffer, 0xff);
            f.slot2 = &text_buffer;
            sprintf(f.local_68, f.slot2, cars[_DAT_00645fcc].position + 1);
        }
        f.y = f.y + 0x10;
        draw_text(f.local_68, f.x, f.y, 0);
    }
}
