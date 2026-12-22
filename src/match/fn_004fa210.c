// MATCH: exact
// Oracle function at virtual address 0x004fa210.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0058a5f8;
extern int DAT_0058a5fc;
extern int DAT_0058a600;
extern int DAT_00638ba8;
extern char DAT_00645fca;
extern char DAT_0066d110;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern char DAT_00715080;
extern char s_pit_men_pcx_0071b5dc[];
extern char s_racebutt_edy_0071b5e8[];
extern char s_test_scr_pcx_0071b5cc[];
unsigned int FUN_00403460(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int FUN_004039a0();
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0040d760(void);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_004126e0(void);
int FUN_00412760(void);
int FUN_00414540(unsigned int param_1);
int FUN_004654a0(void);
int FUN_004a7e80(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_004fb150(int param_1);
int FUN_004fb250(int param_1);
int FUN_004fb310(int param_1);
int sprintf();

void FUN_004fa210(void)
{
    struct {
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int x;
        int width;
        char text[200];
        int local8;
    } f;

    if (DAT_00715080 != '_') {
        sprintf(f.text, s_test_scr_pcx_0071b5cc);
        FUN_00411d80(f.text, 4);
        FUN_004654a0();
        FUN_004a7e80(DAT_0058a600, DAT_0058a5fc, 2, 0x7fff);
        FUN_00411d80(s_pit_men_pcx_0071b5dc, 0x34);
        f.x = 0x2e;
        DAT_006dd4f8 = 10;
        FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_0058a600 * 0xe78] * 0x14, f.x + 2, 0x1ab
            , 9);
        DAT_006dd4f8 = 0xe0;
        FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_0058a600 * 0xe78] * 0x14, f.x, 0x1a9
            , 9);
        DAT_006dc7e0 = (unsigned short)DAT_0058a600;
        FUN_0040d760();
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x2321, &DAT_006dace0, 0xff);
        f.cache1 = (int)&DAT_006dace0;
        f.width = FUN_004039a0(f.cache1, f.x, 0x37, 4);
        FUN_004039a0(&DAT_0066d110, f.width + 7, 0x37, 6);
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x2720, &DAT_006dace0, 0xff);
        f.cache2 = (int)&DAT_006dace0;
        FUN_004039a0(f.cache2, f.x, 0x69, 0);
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x2721, &DAT_006dace0, 0xff);
        f.cache3 = (int)&DAT_006dace0;
        FUN_004039a0(f.cache3, f.x, 0x82, 0);
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x3b2d, &DAT_006dace0, 0xff);
        f.cache4 = (int)&DAT_006dace0;
        FUN_004039a0(f.cache4, f.x, 0x96, 0);
        FUN_004126e0();
        DAT_00715080 = '_';
    }
    else {
        FUN_00412760();
    }
    FUN_00403460(s_racebutt_edy_0071b5e8, DAT_00713cf0, 400, DAT_00645fca + 0x4e);
    FUN_00409ad0(0x262, 0x19, 0x18, 0x18, 0x600);
    FUN_00407de0(0x262, 0x19, 0x27a, 0x31, 10, 10, 0);
    FUN_004091c0(0, 0x265, 0x1b, 0x14, 0x14, DAT_00713cf0);
    if (DAT_0058a5fc == -1) {
    }
    else {
        f.local8 = (int)*(short *)(DAT_0058a5f8 * 0x606 + 0x22 + DAT_00638ba8);
        FUN_00414540(f.local8);
        FUN_004091c0(0, 0x113, 0x4c, 0x40, 0x40, DAT_00713cf0);
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x271f, &DAT_006dace0, 0xff);
        f.cache5 = (int)&DAT_006dace0;
        FUN_004039a0(f.cache5, 0x2d, 0x50, 0);
        DAT_006dd4f8 = 0xb;
        FUN_004039a0(FUN_004087b0(f.local8), 0x82, 0x50, 0);
        FUN_004fb150(0);
    }
    FUN_004fb250(0);
    FUN_004fb310(0);
}
