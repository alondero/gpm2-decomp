// MATCH: exact
// Oracle function at virtual address 0x00479d40.

int FUN_0047a060(int param_1, int param_2, int param_3, unsigned int param_4, int param_5);

void FUN_00479d40(unsigned int param_1, unsigned int param_2, int param_3)
{
    unsigned int local_60 [23];

    local_60[0x11] = 0;
    local_60[0x12] = 3;
    local_60[0x13] = 4;
    local_60[0x14] = 5;
    local_60[0x15] = 0x14;
    local_60[0x16] = 0x15;
    local_60[0] = 0;
    local_60[1] = 1;
    local_60[2] = 2;
    local_60[3] = 6;
    local_60[4] = 7;
    local_60[5] = 8;
    local_60[6] = 9;
    local_60[7] = 10;
    local_60[8] = 0xb;
    local_60[9] = 0xc;
    local_60[10] = 0xd;
    local_60[0xb] = 0xe;
    local_60[0xc] = 0xf;
    local_60[0xd] = 0x10;
    local_60[0xe] = 0x11;
    local_60[0xf] = 0x12;
    local_60[0x10] = 0x13;
    for (; local_60[0x11] < 5; local_60[0x11] = local_60[0x11] + 1) {
        FUN_0047a060(param_1, param_2, local_60[local_60[0x11] + 0x12], 0xffffffff, 0);
    }
    if (param_3 != 0) {
        for (local_60[0x11] = 0; local_60[0x11] < 0x11; local_60[0x11] = local_60[0x11] + 1) {
            FUN_0047a060(param_1, param_2, local_60[local_60[0x11]], 0xffffffff, 0);
        }
    }
}
