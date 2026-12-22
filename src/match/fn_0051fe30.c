// MATCH: exact
// Oracle function at virtual address 0x0051fe30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#pragma intrinsic(memset)
#undef sprintf
#undef strcpy

extern unsigned char DAT_0066d3e0;
extern unsigned char DAT_0066d3e1;
extern unsigned char DAT_0066d3e2;
extern unsigned char DAT_0066d3e4;
extern unsigned char DAT_0066d3e6;
extern unsigned char DAT_0066d3e8;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069ec11;
extern unsigned char DAT_0069ec12;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071c2e8;
extern unsigned char DAT_0071c2ec;
extern char s___2d___2d___3d_0071c2f8[];
extern char s_______0071c2f0[];
int FUN_004039a0();
unsigned char * FUN_004087b0(int param_1);
int FUN_0040bd30(char param_1);
int sprintf();
int strcpy();

void FUN_0051fe30(void)
{
    struct frame {
        int cache2356;
        int cache2355;
        int cache2354;
        int cache2353;
        int cache2352;
        int cache_bits;
        int cache_driver;
        int cache2349;
        int cache2348;
        int row;
        char driver[135];
        int x;
        int y;
        int count;
        char text[320];
    } f;

    f.x = 0x20;
    f.count = 0;
    f.driver[0] = 0;
    memset(f.driver + 1, 0, 0x86);
    f.y = 0x5a;
    FUN_0040bd30(0x54);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x2348, &DAT_006dace0, 0xff);
    f.cache2348 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache2348, 0x20, 0x41, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2349, &DAT_006dace0, 0xff);
    f.cache2349 = (int)&DAT_006dace0;
    f.x = FUN_004039a0(f.cache2349, 0x20, f.y, 0);
    if ((&DAT_0069ec12)[DAT_006dc7e0 * 0xe78] != 0) {
        LoadStringA(DAT_006f7348, 0x234a, &DAT_006dace0, 0xff);
        f.cache_driver = (int)&DAT_006dace0;
        strcpy(f.driver, f.cache_driver);
    }
    for (f.row = 0; f.row < 6; f.row = f.row + 1) {
        if (((1 << (unsigned char)f.row) & (unsigned int)(unsigned char)(&DAT_0066d3e1)[DAT_006dc7e0 * 10]) != 0) {
            LoadStringA(DAT_006f7348, f.row + 0x234b, &DAT_006dace0, 0xff);
            f.cache_bits = (int)&DAT_006dace0;
            sprintf(f.text, f.cache_bits, f.driver);
            (&DAT_0069ec11)[DAT_006dc7e0 * 0xe78] =
                (&DAT_0069ec11)[DAT_006dc7e0 * 0xe78] | (unsigned char)(1 << (unsigned char)f.row);
            if (f.count == 1) {
                f.y = f.y + 0x10;
                LoadStringA(DAT_006f7348, 0x2352, &DAT_006e8a00, 0xff);
                f.cache2352 = (int)&DAT_006e8a00;
                f.x = FUN_004039a0(f.cache2352, 0x20, f.y, 0);
            }
            f.x = FUN_004039a0(f.text, f.x, f.y, 0);
            f.count = f.count + 1;
        }
    }
    if ((&DAT_0066d3e1)[DAT_006dc7e0 * 10] == 0) {
        LoadStringA(DAT_006f7348, 0x2353, &DAT_006dace0, 0xff);
        f.cache2353 = (int)&DAT_006dace0;
        f.x = FUN_004039a0(f.cache2353, f.x, f.y, 0);
    }
    f.x = FUN_004039a0(&DAT_0071c2e8, f.x, f.y, 0);
    f.y = f.y + 0x20;
    for (f.row = 0; f.row < 4; f.row = f.row + 1) {
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x2354, &DAT_006dace0, 0xff);
        f.cache2354 = (int)&DAT_006dace0;
        f.x = FUN_004039a0(f.cache2354, 0x20, f.y, 0);
        DAT_006dd4f8 = 0xb;
        f.x = FUN_004039a0(FUN_004087b0((&DAT_0066d3e2)[f.row * 10]), f.x, f.y, 0);
        f.x = FUN_004039a0(&DAT_0071c2ec, f.x, f.y, 0);
        DAT_006dd4f8 = 0xdc;
        f.x = FUN_004039a0(&DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)
            [(unsigned int)(unsigned char)(&DAT_0066d3e0)[f.row * 10] * 0xe78] * 0x14,
            f.x, f.y, 0);
        f.y = f.y + 0x10;
        LoadStringA(DAT_006f7348, 0x2355, &DAT_006dace0, 0xff);
        f.cache2355 = (int)&DAT_006dace0;
        f.x = FUN_004039a0(f.cache2355, 0x20, f.y, 0);
        DAT_006dd4f8 = 0xb;
        if (*(unsigned short *)(&DAT_0066d3e4 + f.row * 10) == 9999) {
            sprintf(f.text, s_______0071c2f0);
        }
        else {
            sprintf(f.text, s___2d___2d___3d_0071c2f8, (unsigned int)*(unsigned short *)(&DAT_0066d3e4 + f.row * 10),
                (unsigned int)*(unsigned short *)(&DAT_0066d3e6 + f.row * 10),
                (unsigned int)*(unsigned short *)(&DAT_0066d3e8 + f.row * 10));
        }
        FUN_004039a0(f.text, f.x, f.y, 0);
        f.y = f.y + 0x10;
        if (f.row == 0) {
            DAT_006dd4f8 = 100;
            f.y = f.y + 0x10;
            LoadStringA(DAT_006f7348, 0x2356, &DAT_006dace0, 0xff);
            f.cache2356 = (int)&DAT_006dace0;
            FUN_004039a0(f.cache2356, 0x20, f.y, 0);
            f.y = f.y + 0x10;
        }
    }
}
