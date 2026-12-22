// MATCH: exact
// Oracle function at virtual address 0x00440210.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c998;
extern unsigned char DAT_0069d240;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069def0;
extern unsigned char DAT_0069defd;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_006ac4e0;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006ad150;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3d30;
extern unsigned char DAT_006b60d0;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_0071714c;
extern unsigned char DAT_00717150;
extern unsigned char DAT_00717154;
extern unsigned char DAT_00717158;
extern char s_custom_pcx_00717140[];
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_00440620(void);
int FUN_00440b00(void);
int FUN_00449fb0(unsigned char param_1);
int FUN_0046f4f0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
char * FUN_00477ad0(char *param_1, char *param_2);

void FUN_00440210(int param_1)
{
    struct frame {
        int title;
        int row;
        int step;
        char text[32];
        int x;
        int height;
        int count;
        int selected;
        char *first;
        char *second;
    } f;

    f.step = 0x14;
    DAT_0069c998 = param_1;
    FUN_00411d80(s_custom_pcx_00717140, 0x14);
    if (DAT_0069c998 != 5) {
        f.x = 0x19e;
        f.selected = 0;
        f.count = 0xd;
    }
    else {
        f.x = 0;
        f.selected = 1;
        f.count = 0x10;
    }
    LoadStringA(DAT_006f7348, DAT_0069c998 + 0x11e3, &DAT_006dace0, 0xff);
    f.title = (int)&DAT_006dace0;
    FUN_00405b30(f.title, 0x260, f.x, f.selected, (void *)FUN_00440620, (void *)FUN_00440b00);
    if (DAT_0069c998 != 5) {
        DAT_006f734c = DAT_006f734c - 0xa4;
    }
    else {
        DAT_006f734c = DAT_006f734c - 0x40;
    }
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    if (DAT_0069c998 != 5) {
        FUN_004066f0(0, DAT_006e8eec + 0xc5, 0x50, DAT_006e8eec + 300, f.count * f.step + 0x4a);
    }
    for (f.row = 0; f.row < (f.count + 0); f.row = f.row + 1) {
        f.height = 0xf;
        switch(DAT_0069c998) {
        case 1:
            f.first = &DAT_006b10e0 + (char)(&DAT_006b3d30)[f.row * 0x4c] * 0x14;
            break;
        case 2:
            f.first = &DAT_006aceb0 + (char)(&DAT_006ac4e0)[f.row * 0x4c] * 0x14;
            break;
        case 3:
            f.first = &DAT_0069dc50 + (char)(&DAT_006ad150)[f.row * 0x4c] * 0x14;
            break;
        case 4:
            f.first = &DAT_006b30e0 + (char)(&DAT_0069d240)[f.row * 0x4e] * 0x14;
            break;
        case 5:
            f.first = &DAT_0069e890 + (char)(&DAT_0069def0)[f.row * 0x20] * 0x14;
            f.second = &DAT_006b60d0 + (char)(&DAT_0069defd)[f.row * 0x20] * 0x14;
            f.height = 0xc;
        default:
            break;
        }
        FUN_00477ad0(f.first, f.text);
        FUN_0046f4f0(0x14, (f.step | 0) * f.row + 0x2c, 0xa5, (f.step | 0) * f.row + 0x3e, 0, f.height, f.text, 8);
        if (DAT_0069c998 == 5) {
            FUN_00477ad0(f.second, f.text);
            FUN_0046f4f0(200, (f.step | 0) * f.row + 0x2c, 0x17c, (f.step | 0) * f.row + 0x3e, 0, f.height, f.text, 8);
        }
    }
LOOP0_DONE:
    if (DAT_0069c998 == 5) {
        for (f.row = 0; f.row < (f.count + 0); f.row = f.row + 1) {
            FUN_00405f00(1, &DAT_0071714c, 0x19a, (f.step | 0) * f.row + 0x2b, 2, 0x2d, 0xe, 0, 0x10);
            FUN_00405f00(2, &DAT_00717150, 0x1fe, (f.step | 0) * f.row + 0x2b, 2, 0x3d, 0xe, 0, 8);
        }
    LOOP1_DONE:
        ;
    }
    else {
        for (f.row = 0; f.row < (f.count + 0); f.row = f.row + 1) {
            FUN_00405f00(1, &DAT_00717154, 0x136, (f.step | 0) * f.row + 0x2b, 2, 0x2d, 0xe, 0, 0x10);
            FUN_00405f00(2, &DAT_00717158, 0x19a, (f.step | 0) * f.row + 0x2b, 2, 0x3d, 0xe, 0, 8);
        }
    }
LOOP2_DONE:
    FUN_00406770(0);
}
