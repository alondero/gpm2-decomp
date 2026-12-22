// MATCH: exact
// Oracle function at virtual address 0x0040e6e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short DAT_006b4754;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern char s_per_grp_pcx_0071597c[];
extern char s_td_pman_pcx_00715988[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004112e0(void);
int FUN_00411d80(char *param_1, int param_2);

void FUN_0040e6e0(void)
{
    struct {
        char *slot3;
        char *slot4;
        char *slot2;
        char *slot1;
        char *slot0;
    } s;

    FUN_00411d80(s_per_grp_pcx_0071597c, 0x34);
    FUN_00411d80(s_td_pman_pcx_00715988, 0x34);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x12c3, &text_buffer, 0xff);
    s.slot0 = &text_buffer;
    draw_text(s.slot0, 0x127, 0x113, 0);
    LoadStringA(app_instance, 0x12c4, &text_buffer, 0xff);
    s.slot1 = &text_buffer;
    draw_text(s.slot1, 0x127, 0x122, 0);
    LoadStringA(app_instance, 0x12c5, &text_buffer, 0xff);
    s.slot2 = &text_buffer;
    draw_text(s.slot2, 0x127, 0x131, 0);
    if (FUN_004112e0() != 0) {
        text_colour = 0x8e;
    }
    else {
        text_colour = 100;
    }
    if ((DAT_006b4754 & 8) != 0) {
        LoadStringA(app_instance, 0x23fb, &text_buffer, 0xff);
        s.slot4 = &text_buffer;
        draw_text(s.slot4, 0x127, 0x145, 0);
    }
    else {
        LoadStringA(app_instance, 0x23fc, &text_buffer, 0xff);
        s.slot3 = &text_buffer;
        draw_text(s.slot3, 0x127, 0x145, 0);
    }
}
