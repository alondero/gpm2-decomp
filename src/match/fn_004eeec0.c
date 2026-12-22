// MATCH: exact
// Oracle function at virtual address 0x004eeec0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_005b022c;
extern char DAT_005b0230;
extern int DAT_005b0234;
extern int DAT_005b0238;
extern char DAT_005b0240;
extern char DAT_005b0310;
extern short DAT_005b0b04;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern int DAT_0071b208;
extern int _DAT_005b0228;
extern char s_main_d_pcx_0071b25c[];
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int load_backdrop(char *param_1, unsigned int param_2);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004eec70(void);
int sprintf();

void FUN_004eeec0(void)
{
    struct {
        int saved;
        int deadcopy;
        int i;
        int color;
        int x;
        char filename[52];
        int y;
        char *cursor;
    } f;

    f.y = (int)(unsigned int)(unsigned short)DAT_005b0b04;
    f.deadcopy = (int)(unsigned int)(unsigned char)DAT_005b0230;
    f.x = 5000;
    DAT_005b0238 = DAT_005b0238 + 1;
    if (DAT_005b0238 >= 3) {
        DAT_005b0238 = 0;
        sprintf(f.filename, s_main_d_pcx_0071b25c, DAT_0071b208);
        if (DAT_0071b208 == 1) {
            load_backdrop(f.filename, 4);
        }
        else {
            load_backdrop(f.filename, 0x14);
        }
        DAT_0071b208 = DAT_0071b208 + 1;
        if (0x14 < DAT_0071b208) {
            DAT_0071b208 = 1;
        }
        f.x = f.x + *(int *)(&DAT_005b0310 + DAT_005b022c * 4);
        f.y = 0x14;
        f.y = f.y + ((0xe - *(int *)(&DAT_005b0240 + DAT_005b022c * 4)) / 2) * 0x17;
        for (f.i = 0; f.i < *(int *)(&DAT_005b0240 + DAT_005b022c * 4); f.i = f.i + 1, f.x = f.x + 1) {
            LoadStringA(app_instance, f.x, &text_buffer, 0xff);
            f.cursor = &text_buffer;
            if (*f.cursor == '*') {
                f.color = 0xe0;
                f.cursor = f.cursor + 1;
            }
            else {
                f.color = 0xdc;
            }
            text_colour = 10;
            draw_centred_text(f.cursor, 0x142, f.y + 2, 9);
            text_colour = f.color;
            draw_centred_text(f.cursor, 0x140, f.y, 9);
            f.y = f.y + 0x20;
        }
        f.saved = DAT_005b022c;
        DAT_005b022c = DAT_005b022c + 1;
        if ((&DAT_005b0234)[0] <= f.saved) {
            DAT_005b022c = 0;
            FUN_004eec70();
        }
        else {
            show_area(0, 0, 0x280, 0x1cc);
        }
    }
    else {
        _DAT_005b0228 = _DAT_005b0228 - 1;
    }
}
