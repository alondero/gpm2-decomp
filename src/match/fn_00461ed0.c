// MATCH: exact
// Oracle function at virtual address 0x00461ed0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int page_choice_1;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_number(int param_1, int param_2, int param_3, int param_4);
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00461fe0(int param_1);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_00461ed0(int param_1)
{
    struct {
        unsigned int address2;
        unsigned int address1;
        unsigned int local_c;
        unsigned int uVar1;
    } f;

    if (page_choice_1 != 0) {
        f.local_c = 300;
    }
    else {
        f.local_c = 0x14a;
    }
    restore_area(0x1e, f.local_c, 300, 0x12);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2228, &text_buffer, 0xff);
    f.address1 = (unsigned int)&text_buffer;
    f.uVar1 = draw_text((unsigned char *)f.address1, 0x1e, f.local_c, 6);
    text_colour = 0xb;
    f.uVar1 = draw_number(FUN_00461fe0((int)player_team), f.uVar1, f.local_c, 6);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2229, &text_buffer, 0xff);
    f.address2 = (unsigned int)&text_buffer;
    draw_text((unsigned char *)f.address2, f.uVar1, f.local_c, 6);
    if (param_1 != 0) {
        show_area(0x1e, f.local_c, 0x212, 0x12);
    }
}
