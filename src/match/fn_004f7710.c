// MATCH: exact
// Oracle function at virtual address 0x004f7710.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_0071b33c;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int FUN_0049d8e0(void);
int FUN_0049dce0(void);
int FUN_0049fc90(void);
int FUN_004a1450(void);
int FUN_004f58c0(int param_1);

void FUN_004f7710(void)
{
    int local_10[4];

    local_10[3] = FUN_004f58c0(6);
    if (((local_10[3] != -1) && (*(int *)(&DAT_0058abc8 + DAT_0071b33c * 0x555a) != 0)) &&
        (*(int *)((int)&DAT_0058abcc + DAT_0071b33c * 0x555a) != 0)) {
        FUN_0049d850(0, 0, 0x13a, 0xe2);
        FUN_004a1450();
        FUN_00427b70(0x1a, 0x22, 0x108, 0x8a, 0xb);
        if (((DAT_0066dc37 == 1) || (DAT_0066dc37 == 3)) || (DAT_0066dc37 == 4)) {
            LoadStringA((&DAT_006f7348)[0], DAT_0066dc37 + 0x261, &DAT_006dace0, 0xff);
            local_10[1] = (int)&DAT_006dace0;
            local_10[2] = FUN_00407d40(local_10[1], 10);
            DAT_006dd4f8 = 10;
            LoadStringA(DAT_006f7348, DAT_0066dc37 + 0x261, &DAT_006dace0, 0xff);
            local_10[0] = (int)&DAT_006dace0;
            FUN_004039a0(local_10[0], 0x9d - local_10[2] / 2, 0x5a, 10);
        }
        else {
            FUN_0049d8e0();
            if (DAT_0066dc37 == 2) {
                FUN_0049dce0();
            }
            else {
                FUN_0049fc90();
            }
        }
    }
}
