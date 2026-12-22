// MATCH: exact
// Oracle function at virtual address 0x004eb900.

#define WIN32_LEAN_AND_MEAN
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strchr
#undef strcpy
#include "driver.h"
#include "team.h"

extern short DAT_0066dc40;
extern short DAT_0066dc4e;
extern short DAT_0066dc5c;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern int DAT_00713cf0;
int draw_centred_text();
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00414540(unsigned int param_1);
char * FUN_00520450(char *param_1);
int strchr();
int strcpy();

void FUN_004eb900(void)
{
    struct frame {
        int cache2392;
        int cache2391;
        int cache22fa;
        int y;
        char *split;
        char text[100];
        int xright;
        int xmiddle;
        int xleft;
    } f;

    f.xleft = 0x91;
    f.xmiddle = 0x12f;
    f.xright = 0x1cb;
    FUN_0040bd30(0x48);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x22fa, &text_buffer, 0xff);
    f.cache22fa = (int)&text_buffer;
    draw_centred_text(f.cache22fa, f.xmiddle, 0x11e, 4);
    if ((unsigned int)teams[(unsigned int)drivers[DAT_0066dc40].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    strcpy(f.text, (char *)driver_name((int)DAT_0066dc40));
    f.split = strchr(f.text, 0x20);
    *f.split = 0;
    f.split = f.split + 1;
    draw_centred_text(f.text, f.xmiddle, 0x130, 4);
    draw_centred_text(f.split, f.xmiddle, 0x140, 4);
    FUN_00414540((int)DAT_0066dc40);
    draw_picture(0, 0x10f, 0x16b, 0x40, 0x40, DAT_00713cf0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2391, &text_buffer, 0xff);
    f.cache2391 = (int)&text_buffer;
    draw_centred_text(f.cache2391, f.xleft, 0x144, 4);
    LoadStringA(app_instance, 0x2392, &text_buffer, 0xff);
    f.cache2392 = (int)&text_buffer;
    draw_centred_text(f.cache2392, f.xright, 0x155, 4);
    if ((unsigned int)teams[(unsigned int)drivers[DAT_0066dc4e].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    strcpy(f.text, (char *)driver_name((int)DAT_0066dc4e));
    f.y = 0x156;
    f.split = strchr(f.text, 0x20);
    if (f.split != (char *)0x0) {
        *f.split = 0;
        draw_centred_text(f.text, f.xleft, f.y, 4);
        *f.split = ' ';
        f.y = f.y + 0x10;
    }
    draw_centred_text((int)FUN_00520450(f.text), f.xleft, f.y, 4);
    FUN_00414540((int)DAT_0066dc4e);
    draw_picture(0, 0x71, 0x188, 0x40, 0x40, DAT_00713cf0);
    if ((unsigned int)teams[(unsigned int)drivers[DAT_0066dc5c].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    strcpy(f.text, (char *)driver_name((int)DAT_0066dc5c));
    f.y = 0x165;
    f.split = strchr(f.text, 0x20);
    if (f.split != (char *)0x0) {
        *f.split = 0;
        draw_centred_text(f.text, f.xright, f.y, 4);
        *f.split = ' ';
        f.y = f.y + 0x10;
    }
    draw_centred_text((int)FUN_00520450(f.text), f.xright, f.y, 4);
    FUN_00414540((int)DAT_0066dc5c);
    draw_picture(0, 0x1ab, 0x188, 0x40, 0x40, DAT_00713cf0);
}
