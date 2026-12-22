// MATCH: exact
// Oracle function at virtual address 0x004e8710.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern char DAT_00661110;
extern short DAT_0066dc40;
extern short DAT_0066dc42;
extern short DAT_0066dc44;
extern short DAT_0066dc46;
extern short DAT_0066dc48;
extern short DAT_0066dc4a;
extern short DAT_0066dc4c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069eb3b;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071b040;
extern char s_2_00_00_000_0071b020[];
extern char s___2d__0071b018[];
extern char s__d___2d___2d___3d_0071b02c[];
int FUN_004039a0();
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00407d40(int param_1, unsigned int param_2);
unsigned char * FUN_004087b0(int param_1);
int FUN_0040bd30(char param_1);
int sprintf();
int strcpy();

void FUN_004e8710(void)
{
    struct {
        char *retired_text;
        char *gap_text;
        int row_offset;
        char *header8;
        char *header7;
        char *header6;
        char *header5;
        char *header4;
        char *header3;
        char *header2;
        char *header1;
        char *title_format;
        int loop;
        int y;
        int x;
        char text[100];
    } frame;

    frame.loop = 0;
    FUN_0040bd30(0x22);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1b97, &DAT_006dace0, 0xff);
    frame.title_format = &DAT_006dace0;
    sprintf(frame.text, frame.title_format);
    DAT_006dd4f8 = 10;
    FUN_00403d00(frame.text, 0x142, 0x3f, 9);
    DAT_006dd4f8 = 0xe0;
    FUN_00403d00(frame.text, 0x140, 0x3d, 9);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1b99, &DAT_006dace0, 0xff);
    frame.header1 = &DAT_006dace0;
    FUN_004039a0(frame.header1, 7, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b99, &DAT_006dace0, 0xff);
    frame.header2 = &DAT_006dace0;
    FUN_004039a0(frame.header2, 0x145, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, &DAT_006dace0, 0xff);
    frame.header3 = &DAT_006dace0;
    FUN_004039a0(frame.header3, 0x8e, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, &DAT_006dace0, 0xff);
    frame.header4 = &DAT_006dace0;
    FUN_004039a0(frame.header4, 0x1cc, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, &DAT_006dace0, 0xff);
    frame.header5 = &DAT_006dace0;
    FUN_004039a0(frame.header5, 0xe4, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, &DAT_006dace0, 0xff);
    frame.header6 = &DAT_006dace0;
    FUN_004039a0(frame.header6, 0x223, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9c, &DAT_006dace0, 0xff);
    frame.header7 = &DAT_006dace0;
    FUN_004039a0(frame.header7, 0x125, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9c, &DAT_006dace0, 0xff);
    frame.header8 = &DAT_006dace0;
    FUN_004039a0(frame.header8, 0x263, 0x88, 0);
    DAT_006dd4f8 = 0xb;
    for (; frame.loop < 0x1a; frame.loop = frame.loop + 1) {
        if (((&DAT_0066dc42)[frame.loop * 7] != -1) &&
            (0 <= (&DAT_0066dc40)[frame.loop * 7])) {
            if (frame.loop >= 0xd) {
                frame.x = 0x145;
            }
            else {
                frame.x = 7;
            }
            if (frame.loop >= 0xd) {
                frame.row_offset = (frame.loop - 0xd) * 0x10;
            }
            else {
                frame.row_offset = frame.loop * 0x10;
            }
            frame.y = frame.row_offset + 0x98;
            DAT_006dd4f8 = 0xb;
            if ((unsigned char)(&DAT_0069eb3b)[(&DAT_0066dc42)[frame.loop * 7] * 0xe78] == 1) {
                DAT_006dd4f8 = 0xdc;
            }
            sprintf(frame.text, s___2d__0071b018, frame.loop + 1);
            FUN_004039a0(frame.text, frame.x, frame.y, 0);
            FUN_004039a0(FUN_004087b0((int)(&DAT_0066dc40)[frame.loop * 7]), frame.x + 0x16, frame.y, 0);
            FUN_004039a0(&DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(&DAT_0066dc42)[frame.loop * 7] * 0xe78] * 0x14,
                frame.x + 0x87, frame.y, 0);
            if (2 <= (&DAT_0066dc46)[frame.loop * 7]) {
                strcpy(frame.text, s_2_00_00_000_0071b020);
            }
            else {
                sprintf(frame.text, s__d___2d___2d___3d_0071b02c, (int)(&DAT_0066dc46)[frame.loop * 7],
                    (int)(&DAT_0066dc48)[frame.loop * 7], (int)(&DAT_0066dc4a)[frame.loop * 7],
                    (int)(&DAT_0066dc4c)[frame.loop * 7]);
            }
            if ((&DAT_0066dc44)[frame.loop * 7] < DAT_0066dc44) {
                LoadStringA(DAT_006f7348, 0x2405, &DAT_006dace0, 0xff);
                frame.gap_text = &DAT_006dace0;
                sprintf(frame.text, frame.gap_text, (int)DAT_0066dc44 - (int)(&DAT_0066dc44)[frame.loop * 7]);
            }
            else if ((unsigned char)(&DAT_00661110)[frame.loop] != 0) {
                LoadStringA(DAT_006f7348, 0x22f9, &DAT_006dace0, 0xff);
                frame.retired_text = &DAT_006dace0;
                strcpy(frame.text, frame.retired_text);
            }
            FUN_004039a0(frame.text, frame.x + 0xdf, frame.y, 0);
            sprintf(frame.text, &DAT_0071b040, (int)(&DAT_0066dc44)[frame.loop * 7]);
            FUN_004039a0(frame.text, (frame.x + 0x12e) - FUN_00407d40((int)frame.text, 0), frame.y, 0);
        }
    }
}
