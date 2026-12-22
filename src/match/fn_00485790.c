// MATCH: exact
// Oracle function at virtual address 0x00485790.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern unsigned int _DAT_00645fcc;
int FUN_004039a0();
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
unsigned char * FUN_004087b0(int param_1);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_00527180(int param_1);
int sprintf();

void FUN_00485790(void)
{
    struct frame {
        char *slot2;
        char *slot1;
        char *slot0;
        int y;
        int height;
        int x;
        int width;
        char local_68 [100];
    } f;

    f.width = 0x6e;
    f.height = 0x44;
    f.x = (int)*(short *)(_DAT_00645fcc * 0x606 + DAT_00638ba8) + 0x14;
    f.y = (int)*(short *)(_DAT_00645fcc * 0x606 + 2 + DAT_00638ba8) + 0x14;
    if (f.x + f.width >= 0x27f) {
        f.x = 0x27f - f.width;
    }
    if (f.y + f.height >= 0x19a) {
        f.y = 0x19a - f.height;
    }
    if (DAT_0066dc37 != 5) {
        f.height = f.height - 0x10;
    }
    FUN_00409ad0(f.x, f.y, f.width, f.height, 0x700);
    FUN_00407de0(f.x, f.y, f.x + f.width, f.y + f.height, 10, 10, 0);
    f.x = f.x + 3;
    if ((&DAT_0069eb3b)[*(short *)(_DAT_00645fcc * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) {
        DAT_006dd4f8 = 0x19;
    }
    else {
        DAT_006dd4f8 = 0xa;
    }
    if ((&DAT_0069eb3b)[*(short *)(_DAT_00645fcc * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) {
        DAT_006dd4f8 = 0xdc;
    }
    else {
        DAT_006dd4f8 = 0xb;
    }
    f.y = f.y + 3;
    FUN_004039a0(FUN_004087b0((int)*(short *)(_DAT_00645fcc * 0x606 + 0x22 + DAT_00638ba8)), f.x, f.y, 0);
    f.y = f.y + 0x10;
    FUN_004039a0(&DAT_0069e0f0 +
        (unsigned int)(unsigned char)(&DAT_0069eb30)
        [*(short *)(_DAT_00645fcc * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14,
        f.x, f.y, 0);
    LoadStringA(DAT_006f7348, 0x25e6, &DAT_006dace0, 0xff);
    f.slot0 = &DAT_006dace0;
    sprintf(f.local_68, f.slot0, FUN_00527180(_DAT_00645fcc));
    f.y = f.y + 0x10;
    FUN_004039a0(f.local_68, f.x, f.y, 0);
    if (DAT_0066dc37 == 5) {
        if (((*(short *)(_DAT_00645fcc * 0x606 + 6 + DAT_00638ba8) == 0x84) ||
            (*(short *)(_DAT_00645fcc * 0x606 + 6 + DAT_00638ba8) == 0x85)) ||
            (*(short *)(_DAT_00645fcc * 0x606 + 6 + DAT_00638ba8) == 0x86)) {
            LoadStringA(DAT_006f7348, 0x3b99, &DAT_006dace0, 0xff);
            f.slot1 = &DAT_006dace0;
            sprintf(f.local_68, f.slot1);
        }
        else {
            LoadStringA(DAT_006f7348, 0x25e7, &DAT_006dace0, 0xff);
            f.slot2 = &DAT_006dace0;
            sprintf(f.local_68, f.slot2, *(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8) + 1);
        }
        f.y = f.y + 0x10;
        FUN_004039a0(f.local_68, f.x, f.y, 0);
    }
}
