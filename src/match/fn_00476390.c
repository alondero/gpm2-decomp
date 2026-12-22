// MATCH: exact
// Oracle function at virtual address 0x00476390.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00717e48;
extern char DAT_00717e4c;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476ab0(int param_1, int param_2);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_00476390(int param_1, int param_2)
{
    struct {
        int ff;
        int vv;
        int x;
        int width;
        char buffer[152];
    } local_a8;

    FUN_0049d850(0x28, param_1 * 0x10 + 0x136, 0x14a, 0x10);
    DAT_006dd4f8 = 0xdc;
    local_a8.x = param_1 * 0x10 + 0x136;
    LoadStringA(DAT_006f7348, param_1 + 0x17fc, &DAT_006dace0, 0xff);
    local_a8.vv = (int)&DAT_006dace0;
    local_a8.width = FUN_004039a0(local_a8.vv, 0x28, local_a8.x, 0);
    DAT_006dd4f8 = 0xb;
    sprintf(local_a8.buffer, &DAT_00717e48, FUN_00476ab0((int)DAT_006dc7e0, param_1));
    local_a8.width = FUN_004039a0(local_a8.buffer, local_a8.width + 6, local_a8.x, 0);
    DAT_006dd4f8 = 0xdc;
    local_a8.width = FUN_004039a0(&DAT_00717e4c, local_a8.width + 2, local_a8.x, 0);
    LoadStringA(DAT_006f7348, 0x17ff, &DAT_006dace0, 0xff);
    local_a8.ff = (int)&DAT_006dace0;
    local_a8.width = FUN_004039a0(local_a8.ff, local_a8.width + 6, local_a8.x, 0);
    if (param_2 != 0) {
        FUN_0044d6a0(0x28, local_a8.x, 0x14a, 0x10);
    }
}
