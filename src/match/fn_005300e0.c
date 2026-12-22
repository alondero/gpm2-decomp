// MATCH: exact
// Oracle function at virtual address 0x005300e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_0069cf30;
extern short DAT_0069d23c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c784;
extern char DAT_0071c790;
extern char s__d__d_0071c788[];
extern char s_lastpit_pcx_0071c778[];
int FUN_004039a0();
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
unsigned char * FUN_004087b0(int param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_00519640(void);
int sprintf();

void FUN_005300e0(void)
{
    struct frame {
        int ycalc;
        int cache10;
        int cache9;
        int cache8;
        int cache7;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        char *record;
        int row;
        int y;
        int x;
        char text[100];
    } f;

    FUN_00411d80(s_lastpit_pcx_0071c778, 4);
    FUN_00519640();
    DAT_006dd4f8 = 10;
    LoadStringA(DAT_006f7348, 0x3b14, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    FUN_00403d00(f.cache1, 0x140, 0x3f, 9);
    DAT_006dd4f8 = 0xe0;
    LoadStringA(DAT_006f7348, 0x3b14, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_00403d00(f.cache2, 0x140, 0x3d, 9);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1b99, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache3, 7, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b99, &DAT_006dace0, 0xff);
    f.cache4 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache4, 0x145, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, &DAT_006dace0, 0xff);
    f.cache5 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache5, 0x8e, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, &DAT_006dace0, 0xff);
    f.cache6 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache6, 0x1cc, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, &DAT_006dace0, 0xff);
    f.cache7 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache7, 0xe4, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, &DAT_006dace0, 0xff);
    f.cache8 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache8, 0x223, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9c, &DAT_006dace0, 0xff);
    f.cache9 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache9, 0x125, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9c, &DAT_006dace0, 0xff);
    f.cache10 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache10, 0x263, 0x88, 0);
    DAT_006dd4f8 = 0xb;
    f.record = &DAT_0069cf30;
    DAT_006dd4f8 = 0xb;
    for (f.row = 0; f.row < ((int)DAT_0069d23c + 0); f.row = f.row + 1) {
        f.x = f.row < 0xd ? 7 : 0x145;
        f.ycalc = f.row < 0xd ? f.row << 4 : (f.row - 0xd) << 4;
        f.y = f.ycalc + 0x98;
        sprintf(f.text, &DAT_0071c784, f.row + 1);
        FUN_004039a0(f.text, f.x, f.y, 0);
        FUN_004039a0(FUN_004087b0((int)*(short *)(f.record + 2)), f.x + 0x16, f.y, 0);
        FUN_004039a0(&DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)[*(short *)(f.record + 4) * 0xe78] * 0x14,
            f.x + 0x87, f.y, 0);
        sprintf(f.text, s__d__d_0071c788, (int)*(short *)(f.record + 10), (int)*(short *)(f.record + 0xc));
        FUN_004039a0(f.text, f.x + 0xdf, f.y, 0);
        sprintf(f.text, &DAT_0071c790, (int)*(short *)(f.record + 0xe));
        FUN_004039a0(f.text, f.x + 0x11f, f.y, 0);
        f.record = f.record + 0x1a;
    }

row_done:
    ;
}
