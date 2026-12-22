// MATCH: exact
// Oracle function at virtual address 0x00524cf0.

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern short DAT_006811a0;
extern int DAT_006dfb08;
int FUN_004051f0(int param_1, int param_2);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004f86d0(int param_1);
int FUN_004f8830(void);

void FUN_00524cf0(int param_1)
{
    short *local_c;
    int local_8;

    local_c = (short *)((int)&DAT_006811a0 + 2);
    if (param_1 != 0) {
        FUN_004f86d0(0);
    }
    DAT_006dfb08 = 0xb;
    for (local_8 = 0; local_8 < DAT_006811a0;
        local_8 = local_8 + 1, local_c = local_c + 7) {
        FUN_004051f0((int)*local_c, (int)local_c[1]);
    }
    local_c = (short *)((int)&DAT_006811a0 + DAT_0054dfac * 0xe + 2);
    DAT_006dfb08 = 10;
    if (DAT_0054dfac <= DAT_0054dfc8) {
        for (local_8 = DAT_0054dfac; (DAT_0054dfc8 | 0) >= local_8;
            local_8 = local_8 + 1, local_c = local_c + 7) {
            FUN_004051f0((int)*local_c, (int)local_c[1]);
        }
    }
    else {
        for (local_8 = DAT_0054dfac; (DAT_0054dfc8 | 0) >= local_8;
            local_8 = local_8 + 1, local_c = local_c + 7) {
            FUN_004051f0((int)*local_c, (int)local_c[1]);
        }
        for (local_8 = DAT_0054dfac; (DAT_0054dfc8 | 0) >= local_8;
            local_8 = local_8 + 1, local_c = local_c + 7) {
            FUN_004051f0((int)*local_c, (int)local_c[1]);
        }
    }
    if (param_1 != 0) {
        FUN_0044d6a0(0, 0, 0x280, 0x1cc);
        FUN_004f8830();
    }
}
