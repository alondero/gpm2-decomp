// MATCH: exact
// Oracle function at virtual address 0x00448020.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_006f7390;
extern char DAT_00716258;
extern char DAT_0071625a;
extern unsigned char DAT_00717340;
extern unsigned char DAT_00717348;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);

void FUN_00448020(void)
{
    struct {
        int cc;
        int ss;
        int ff;
        int first;
        int counter;
        int values[6];
    } local_2c;

    local_2c.values[0] = 0;
    local_2c.values[1] = 0;
    local_2c.values[2] = 0;
    local_2c.values[3] = 0;
    local_2c.values[4] = 0;
    local_2c.values[5] = 0;
    local_2c.counter = 0;
    if (DAT_00716258 == 0) {
        local_2c.values[1] = 1;
    }
    else {
        local_2c.values[0] = 1;
    }
    for (; local_2c.counter < 2; local_2c.counter = local_2c.counter + 1) {
        if (local_2c.values[local_2c.counter] == 1) {
            FUN_004091c0(1, DAT_006e8eec + 0x11, local_2c.counter * 0x19 + 0x46 + DAT_006be744, 0x14, 0x14,
                &DAT_006f7390);
        }
        else {
            FUN_004091c0(0, DAT_006e8eec + 0x11, local_2c.counter * 0x19 + 0x46 + DAT_006be744, 0x14, 0x14,
                &DAT_006f7390);
            if (local_2c.counter < 1) {
                FUN_00406de0(&DAT_00717340, 0x8c, local_2c.counter * 0x19 + 0x46, 0, 0xb);
            }
        }
        LoadStringA(DAT_006f7348, local_2c.counter + 0x853, &DAT_006dace0, 0xff);
        local_2c.first = (int)&DAT_006dace0;
        FUN_00406de0(local_2c.first, 0x2d, local_2c.counter * 0x19 + 0x46, 0, 0xb);
    }
    if (DAT_0071625a == 0) {
        local_2c.values[4] = 1;
    }
    else {
        local_2c.values[3] = 1;
    }
    for (local_2c.counter = 0; local_2c.counter < 2; local_2c.counter = local_2c.counter + 1) {
        if (local_2c.values[local_2c.counter + 3] == 1) {
            FUN_004091c0(1, DAT_006e8eec + 0xe6, local_2c.counter * 0x19 + 0x46 + DAT_006be744, 0x14, 0x14,
                &DAT_006f7390);
        }
        else {
            FUN_004091c0(0, DAT_006e8eec + 0xe6, local_2c.counter * 0x19 + 0x46 + DAT_006be744, 0x14, 0x14,
                &DAT_006f7390);
            if (local_2c.counter < 1) {
                FUN_00406de0(&DAT_00717348, 0x163, local_2c.counter * 0x19 + 0x46, 0, 0xb);
            }
        }
        LoadStringA(DAT_006f7348, local_2c.counter + 0x856, &DAT_006dace0, 0xff);
        local_2c.ff = (int)&DAT_006dace0;
        FUN_00406de0(local_2c.ff, 0xff, local_2c.counter * 0x19 + 0x46, 0, 0xb);
    }
    LoadStringA(DAT_006f7348, 0x127b, &DAT_006dace0, 0xff);
    local_2c.ss = (int)&DAT_006dace0;
    FUN_00406de0(local_2c.ss, 0x32, 0x23, 0, 100);
    LoadStringA(DAT_006f7348, 0x127c, &DAT_006dace0, 0xff);
    local_2c.cc = (int)&DAT_006dace0;
    FUN_00406de0(local_2c.cc, 0x10e, 0x23, 0, 100);
}
