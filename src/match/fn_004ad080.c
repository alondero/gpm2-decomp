// MATCH: exact
// Oracle function at virtual address 0x004ad080.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memset
#undef strcpy

extern int DAT_0053e1cc;
extern char DAT_0053e1e0;
extern char DAT_0053e23c;
extern char DAT_0053e23d;
extern char text_buffer;
extern int app_instance;
extern char DAT_007190d0;
extern char DAT_007190d4;
extern int _DAT_0053e190;
extern int _DAT_0053e194;
extern int _DAT_0053e198;
extern int _DAT_0053e19c;
extern int _DAT_0053e1a0;
extern int _DAT_0053e1a4;
extern int _DAT_0053e1a8;
extern int _DAT_0053e1b0;
extern int _DAT_0053e1b4;
extern int _DAT_0053e1b8;
extern int _DAT_0053e1bc;
extern int _DAT_0053e1c0;
extern int _DAT_0053e1c4;
extern short _DAT_0053e1c8;
extern short _DAT_0053e1ca;
extern int _DAT_0053e1d0;
extern int _DAT_0053e1d4;
extern int _DAT_0053e1d8;
extern char s___csu_00719100[];
extern char s___gcf_0071910c[];
extern char s___gps_007190d8[];
extern char s___tel_007190e4[];
extern unsigned char DAT_007190e0;
extern unsigned char DAT_007190fc;
extern unsigned char DAT_00719108;
extern unsigned char DAT_00719114;
int memset();
int strcpy();

void FUN_004ad080(unsigned int handle, int mode)
{
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int outer;
        int inner;
    } frame;

    frame.outer = 0;
    memset(&DAT_0053e1e0, 0x20, 0x73);
    LoadStringA(app_instance, 0x17ac, &text_buffer, 0xff);
    frame.text_5 = (int)&text_buffer;
    strcpy(&(&DAT_0053e1e0)[0x2e], frame.text_5);
    strcpy(&(&DAT_0053e1e0)[0x45], &DAT_007190d0);
    strcpy(&(&DAT_0053e1e0)[0x5c], &DAT_007190d4);
    if ((((mode == 1) || (mode == 0x80)) || (mode == 8)) || (mode == 4)) {
        LoadStringA(app_instance, 0x17ad, &text_buffer, 0xff);
        frame.text_4 = (int)&text_buffer;
        strcpy(&DAT_0053e1e0, frame.text_4);
        strcpy(&(&DAT_0053e1e0)[0x17], s___gps_007190d8);
        DAT_0053e1cc = (int)&DAT_007190e0;
    }
    else if ((mode == 0x20) || (mode == 0x40)) {
        LoadStringA(app_instance, 0x17ae, &text_buffer, 0xff);
        frame.text_3 = (int)&text_buffer;
        strcpy(&DAT_0053e1e0, frame.text_3);
        strcpy(&(&DAT_0053e1e0)[0x17], s___tel_007190e4);
        DAT_0053e1cc = (int)&DAT_007190fc;
    }
    else if ((mode == 0x200) || (mode == 0x100)) {
        LoadStringA(app_instance, 0x17af, &text_buffer, 0xff);
        frame.text_2 = (int)&text_buffer;
        strcpy(&DAT_0053e1e0, frame.text_2);
        strcpy(&(&DAT_0053e1e0)[0x17], s___csu_00719100);
        DAT_0053e1cc = (int)&DAT_00719108;
    }
    else {
        LoadStringA(app_instance, 0x17b0, &text_buffer, 0xff);
        frame.text = (int)&text_buffer;
        strcpy(&DAT_0053e1e0, frame.text);
        strcpy(&(&DAT_0053e1e0)[0x17], s___gcf_0071910c);
        DAT_0053e1cc = (int)&DAT_00719114;
    }
    DAT_0053e1cc = &(&DAT_0053e1e0)[0x17];
    for (frame.outer = 0; frame.outer < 5; frame.outer = frame.outer + 1) {
        for (frame.inner = 0; frame.inner < 0x16; frame.inner = frame.inner + 1) {
            if ((&DAT_0053e1e0)[frame.inner + frame.outer * 0x17] == 0) {
                (&DAT_0053e1e0)[frame.inner + frame.outer * 0x17] = 0x20;
            }
        }
        (&DAT_0053e1e0)[frame.inner + frame.outer * 0x17] = 0;
    }
    DAT_0053e23c = 0;
    DAT_0053e23d = 0;
    _DAT_0053e190 = 0x4c;
    _DAT_0053e194 = handle;
    _DAT_0053e198 = 0;
    _DAT_0053e19c = &DAT_0053e1e0;
    _DAT_0053e1a0 = 0;
    _DAT_0053e1a4 = 0;
    _DAT_0053e1a8 = 1;
    _DAT_0053e1b0 = 0x104;
    _DAT_0053e1b4 = 0;
    _DAT_0053e1b8 = 0x200;
    _DAT_0053e1bc = 0;
    _DAT_0053e1c0 = 0;
    _DAT_0053e1c4 = 0;
    _DAT_0053e1c8 = 0;
    _DAT_0053e1ca = 0;
    _DAT_0053e1d0 = 0;
    _DAT_0053e1d4 = 0;
    _DAT_0053e1d8 = 0;
}
