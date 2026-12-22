// MATCH: exact
// Oracle function at virtual address 0x004cf4c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca188;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_td_pman2_pcx_007199c0[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411d80(char *param_1, unsigned int param_2);
int sprintf();

void FUN_004cf4c0(void)
{
    struct {
        char *third_row;
        char *second_row;
        char *first_row;
        char *else_format;
        char *else_text;
        char *if_format;
        char *if_text;
        int y;
        int x;
        char text[272];
    } frame;

    frame.x = 0x140;
    frame.y = 0x5f;
    FUN_00411d80(s_td_pman2_pcx_007199c0, 0x34);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0((&PTR_s_Flavio_Briatore_0071d168)[(unsigned char)(&DAT_0069eb31)[DAT_006dc7e0 * 0xe78]], frame.x,
        frame.y, 0);
    frame.y = frame.y + 0x14;
    if ((unsigned char)(&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] == 0x11) {
        LoadStringA(DAT_006f7348, *(int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c) + 0x131,
            &DAT_006e8a00, 0xff);
        frame.if_text = (char *)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1b6d, &DAT_006dace0, 0xff);
        frame.if_format = (char *)&DAT_006dace0;
        sprintf(frame.text, frame.if_format, frame.if_text);
    }
    else {
        LoadStringA(DAT_006f7348, (unsigned char)(&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] + 0x11f, &DAT_006e8a00,
            0xff);
        frame.else_text = (char *)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1b6d, &DAT_006dace0, 0xff);
        frame.else_format = (char *)&DAT_006dace0;
        sprintf(frame.text, frame.else_format, frame.else_text);
    }
    FUN_004039a0(frame.text, frame.x, frame.y, 0);
    frame.y = frame.y + 0x10;
    LoadStringA(DAT_006f7348, 0x8ad, &DAT_006dace0, 0xff);
    frame.first_row = (char *)&DAT_006dace0;
    FUN_004039a0(frame.first_row, frame.x, frame.y, 0);
    frame.y = frame.y + 0x10;
    LoadStringA(DAT_006f7348, 0x8ae, &DAT_006dace0, 0xff);
    frame.second_row = (char *)&DAT_006dace0;
    FUN_004039a0(frame.second_row, frame.x, frame.y, 0);
    frame.y = frame.y + 0x10;
    LoadStringA(DAT_006f7348, 0x8af, &DAT_006dace0, 0xff);
    frame.third_row = (char *)&DAT_006dace0;
    FUN_004039a0(frame.third_row, frame.x, frame.y, 0);
}
