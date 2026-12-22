// MATCH: exact
// Oracle function at virtual address 0x00407bb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006ac440;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_007153fc;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00407c70(int param_1);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00407bb0(unsigned int param_1, int param_2)
{
    struct {
        int string;
        int box_x;
        int width;
        int header_x;
        int saved;
    } f;

    f.saved = (int)DAT_006dd4f8;
    f.header_x = 0x140;
    f.box_x = 0x1f4;
    if ((unsigned char)DAT_007153fc != 0) {
        DAT_006dd4f8 = 10;
        LoadStringA(DAT_006f7348, 0x12f6, &DAT_006dace0, 0xff);
        f.string = (int)&DAT_006dace0;
        f.width = FUN_004039a0(f.string, f.header_x, 4, 7);
        FUN_004039a0(&DAT_006ac440, f.width + 4, 4, 7);
        FUN_00407c70(param_1);
        DAT_006dd4f8 = (char)f.saved;
        if ((param_2 & 4) == 0) {
            FUN_0044d6a0(f.box_x, 4, 0x8c, 0x14);
        }
    }
}
