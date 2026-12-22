// MATCH: exact
// Oracle function at virtual address 0x00514b30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "car.h"

extern unsigned int DAT_0069c99c;
extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071bf98;
extern char s__d____0071bf9c[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int FUN_00514f50(int param_1);
int sprintf();

void FUN_00514b30(int param_1)
{
    struct {
        int cache5;
        int cache4;
        int cache3;
        int cache1;
        int loop;
        int y;
        int temp;
        int base;
        int uid;
        char text[100];
        int color;
    } f;

    f.loop = 0;
    if (param_1 != 0) {
        restore_area(0x9a, 0xdc, 0xbe, 0xb4);
        restore_area(0x32, 0xdc, 0x46, 0xb4);
    }
    f.y = 0x78;
    text_colour = 0xdc;
    f.base = (int)&cars[DAT_0069c99c].tyres[(unsigned int)cars[DAT_0069c99c].tyre_set];
    f.y = 0xe0;
    for (; f.loop < 8; f.loop = f.loop + 1) {
        FUN_00407de0(0x99, f.y - 2, 0x152, f.y + 0x12, 0xb, 10, 0);
        if (((unsigned int)cars[DAT_0069c99c].tyre_set == f.loop) &&
            ((unsigned int)*(unsigned char *)f.base != 0)) {
            text_colour = 100;
            f.color = (int)text_colour;
        }
        else {
            text_colour = 0xb;
            f.color = (int)text_colour;
        }
        if (f.loop == 7) {
            LoadStringA(app_instance, 0x1ca5, &text_buffer, 0xff);
            f.cache1 = (int)&text_buffer;
            draw_text(f.cache1, 0x33, f.y, 0);
        }
        else {
            LoadStringA(app_instance, 0x1ca6, &text_buffer, 0xff);
            f.cache3 = (int)&text_buffer;
            sprintf(f.text, f.cache3, f.loop + 1);
            f.temp = draw_text(f.text, 0x33, f.y, 0);
        }
        if ((unsigned int)cars[DAT_0069c99c].tyres[f.loop].compound != 0) {
            if (f.loop == 7) {
                LoadStringA(app_instance, 0x1ca7, &text_buffer, 0xff);
                f.cache4 = (int)&text_buffer;
                draw_text(f.cache4, 0x9c, f.y, 0);
            }
            else {
                f.uid = FUN_00514f50((unsigned int)cars[DAT_0069c99c].tyres[f.loop].compound);
                LoadStringA(app_instance, f.uid, &text_buffer, 0xff);
                f.cache5 = (int)&text_buffer;
                f.temp = draw_text(f.cache5, 0x9c, f.y, 0);
            }
            sprintf(f.text, &DAT_0071bf98,
                (unsigned int)cars[DAT_0069c99c].tyres[f.loop].laps);
            f.temp = draw_centred_text(f.text, 0xfa, f.y, 0);
            FUN_00476150(0x11b, f.y, 0x32, 0x10,
                (int)(char)cars[DAT_0069c99c].tyres[f.loop].condition, 100, 0x1c);
            sprintf(f.text, s__d____0071bf9c,
                (int)(char)cars[DAT_0069c99c].tyres[f.loop].condition);
            text_colour = (unsigned char)f.color;
            f.temp = draw_centred_text(f.text, 0x139, f.y, 0);
        }
        f.y = f.y + 0x16;
    }
    if (param_1 != 0) {
        show_area(0x99, 0xdc, 0xbe, 0xb4);
        show_area(0x32, 0xdc, 0x50, 0xb4);
    }
}
