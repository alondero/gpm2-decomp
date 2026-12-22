// MATCH: exact
// Oracle function at virtual address 0x00449390.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_flags;
extern char s_custom_pcx_00717380[];
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_004494d0(void);
int FUN_004498b0(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_00449390(void)
{
    struct {
        int ff;
        int kk;
        int dead;
        int y1;
        int y2;
        int y3;
    } f;

    f.kk = 0x40;
    f.dead = f.kk + 0xd2;
    f.y1 = 0xb4;
    f.y2 = 0x140;
    f.y3 = 0x1cc;
    DAT_0069c998 = 0;
    DAT_0069c99c = 0;
    FUN_00411d80(s_custom_pcx_00717380, 0x14);
    LoadStringA(app_instance, 0x242f, &text_buffer, 0xff);
    f.ff = (int)&text_buffer;
    FUN_00405b30(f.ff, 0x260, 0x168, 0, FUN_004494d0, FUN_004498b0);
    panel_x = 0xf;
    panel_y = 0x22;
    panel_flags = panel_flags | 0x20;
    FUN_00449fb0(1);
    FUN_00406630(1, f.y1 - panel_x, f.kk, 0x88, 0xd0);
    FUN_00406630(1, f.y2 - panel_x, f.kk, 0x88, 0xd0);
    FUN_00406630(2, f.y3 - panel_x, f.kk, 0x88, 0xd0);
    FUN_00406770(0);
}
