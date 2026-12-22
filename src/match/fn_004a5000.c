// MATCH: exact
// Oracle function at virtual address 0x004a5000.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069f2a1;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);

void FUN_004a5000(void)
{
    struct {
        int second_text;
        int first_text;
        int index;
        int y;
        int row_x;
        int x;
    } f;

    f.y = 0x4b;
    f.index = 0;
    f.x = 0x41;
    f.row_x = 0x55;
    FUN_0040bd30(0x2f);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x3b30, &DAT_006dace0, 0xff);
    f.first_text = (int)&DAT_006dace0;
    FUN_004039a0(f.first_text, f.x, 0x28, 4);
    f.y = f.y + 6;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1c1a, &DAT_006dace0, 0xff);
    f.second_text = (int)&DAT_006dace0;
    FUN_004039a0(f.second_text, f.x, f.y, 0);
    DAT_006dd4f8 = 0xb;
    for (; f.index < 0xd; f.index = f.index + 1) {
        if ((&DAT_0069f2a1)[f.index * 0xe78] != 0) {
            f.y = f.y + 0x10;
            FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.index * 0xe78] * 0x14,
                f.row_x, f.y, 0);
        }
    }
}
