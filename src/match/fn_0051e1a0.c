// MATCH: exact
// Oracle function at virtual address 0x0051e1a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0054e130;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_00645d02;
extern unsigned char DAT_0066dc37;
extern char DAT_006dace0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715088;
extern char DAT_0071c2d8;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(unsigned char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00450010(int param_1);
int FUN_00487760(void);
int FUN_004f7d80(int param_1, unsigned int param_2);
int FUN_0051e690(void);
int FUN_0051e7c0(void);
int FUN_005232f0(void);
int FUN_00527040(void);

void FUN_0051e1a0(void)
{
    struct {
        int temp9;
        char *fmt10;
        int temp8;
        char *fmt9;
        int temp7;
        char *fmt8;
        int temp6;
        char *fmt7;
        int temp5;
        char *fmt6;
        int temp4;
        char *fmt5;
        int temp3;
        char *fmt4;
        int temp2;
        char *fmt3;
        int temp1;
        char *fmt2;
        char *fmt1;
        char *fmt0;
        char *error_text;
        char *error_title;
        int id;
    } frame;

    frame.id = 0x2135;
    if ((8 <= *(unsigned char *)(DAT_00645d00 * 0x606 + 0x514 + DAT_00638ba8)) ||
        ((DAT_0066dc37 == 5) && (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x82))) {
        LoadStringA(DAT_006f7348, 0x2404, &DAT_006e8a00, 0xff);
        frame.error_title = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x3b70, &DAT_006dace0, 0xff);
        frame.error_text = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, frame.error_text, frame.error_title, 0);
    }
    else {
        DAT_0054e130 = (unsigned int)*(unsigned char *)(DAT_00645d00 * 0x606 + 0x16 + DAT_00638ba8);
        FUN_00487760();
        FUN_005232f0();
        FUN_00527040();
        LoadStringA(DAT_006f7348, 0x2340, &DAT_006dace0, 0xff);
        frame.fmt0 = &DAT_006dace0;
        FUN_00405b30(frame.fmt0, 0x1e0, 0x140, 0, FUN_0051e690, FUN_0051e7c0);
        FUN_00405c90(1);
        FUN_00405f00(0, &DAT_0071c2d8, 0x1a8, 0xf6, 1, 0x70, 0,
            ((((unsigned int)*(short *)(DAT_00645d00 * 0x606 + 0x74 + DAT_00638ba8)) & 0x200) < 1 ? 2 : 0) + 0xb,
            0x8000);
        LoadStringA(DAT_006f7348, 0x2342, &DAT_006dace0, 0xff);
        frame.fmt1 = &DAT_006dace0;
        FUN_00405f00(3, frame.fmt1, 0, 0xae, 6, 99, 1, 0, 0x800);
        frame.temp1 = frame.id;
        frame.id++;
        LoadStringA(DAT_006f7348, frame.temp1, &DAT_006dace0, 0xff);
        frame.fmt2 = &DAT_006dace0;
        FUN_00405f00(3, frame.fmt2, 0, 0x3c, 6, 0x62, 1, 0, 0x400);
        frame.temp2 = frame.id;
        frame.id++;
        LoadStringA(DAT_006f7348, frame.temp2, &DAT_006dace0, 0xff);
        frame.fmt3 = &DAT_006dace0;
        FUN_00405f00(3, frame.fmt3, 0, 0x62, 6, 0x61, 1, 0, 0x400);
        frame.temp3 = frame.id;
        frame.id++;
        LoadStringA(DAT_006f7348, frame.temp3, &DAT_006dace0, 0xff);
        frame.fmt4 = &DAT_006dace0;
        FUN_00405f00(3, frame.fmt4, 0, 0x88, 6, 0x74, 7, 0, 0x400);
        frame.temp4 = frame.id;
        frame.id++;
        LoadStringA(DAT_006f7348, frame.temp4, &DAT_006dace0, 0xff);
        frame.fmt5 = &DAT_006dace0;
        FUN_00405f00(3, frame.fmt5, 0, 0xae, 6, 0x64, 1, 0, 0x400);
        frame.temp5 = frame.id;
        frame.id++;
        LoadStringA(DAT_006f7348, frame.temp5, &DAT_006dace0, 0xff);
        frame.fmt6 = &DAT_006dace0;
        FUN_00405f00(3, frame.fmt6, 0, 0xd4, 6, 0x65, 1, 0, 0x400);
        frame.temp6 = frame.id;
        frame.id++;
        LoadStringA(DAT_006f7348, frame.temp6, &DAT_006dace0, 0xff);
        frame.fmt7 = &DAT_006dace0;
        FUN_00405f00(3, frame.fmt7, 0, 0x3c, 6, 0x6d, 1, 0, 0x800);
        frame.temp7 = frame.id;
        frame.id++;
        LoadStringA(DAT_006f7348, frame.temp7, &DAT_006dace0, 0xff);
        frame.fmt8 = &DAT_006dace0;
        FUN_00405f00(3, frame.fmt8, 0, 0x62, 6, 0x71, 7, 0, 0x800);
        frame.temp8 = frame.id;
        frame.id++;
        LoadStringA(DAT_006f7348, frame.temp8, &DAT_006dace0, 0xff);
        frame.fmt9 = &DAT_006dace0;
        FUN_00405f00(3, frame.fmt9, 0, 0x88, 6, 0x6e, 6, 0, 0x800);
        frame.temp9 = frame.id;
        frame.id++;
        LoadStringA(DAT_006f7348, frame.temp9, &DAT_006dace0, 0xff);
        frame.fmt10 = &DAT_006dace0;
        FUN_00405f00(3, frame.fmt10, 0, 0xd4, 6, 0x74, 1, 0, 0x800);
        if ((DAT_0066dc37 != 5) || (DAT_00645d02 == 5)) {
            FUN_00450010(DAT_00715088 - 1);
        }
        FUN_00406770(0);
        FUN_004f7d80(0, DAT_006e932c);
    }
}
