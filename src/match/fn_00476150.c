// MATCH: exact
// Oracle function at virtual address 0x00476150.

extern char DAT_006dd4f8;
extern char DAT_00717e3c;
extern char s__d____00717e40[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int sprintf();

void FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    int local_28;
    int local_24;
    int local_20;
    char local_1c [20];
    int local_8;

    local_8 = (int)DAT_006dd4f8;
    if (param_5 < 0) {
        param_5 = 0;
    }
    if (param_6 < param_5) {
        param_5 = param_6;
    }
    if (param_6 == 0) {
        local_20 = 1;
    }
    else {
        local_20 = (param_5 * param_3) / param_6;
    }
    if ((param_7 & 8) == 0) {
        FUN_00409ad0(param_1, param_2, param_3 + 1, param_4 + 1, 0x700);
    }
    if ((param_7 & 0x10) != 0) {
        local_20 = param_3 - local_20;
        for (local_24 = param_3; local_20 <= local_24; local_24 = local_24 - 1) {
            local_28 = 10 - ((local_24 * 100) / param_3) / 10;
            FUN_00405530(param_1 * 1 + local_24, param_2, param_1 * 1 + local_24, param_4 + param_2 + 1,
                local_28 + 0x17);
        }
    }
    else {
        for (local_24 = 0; local_24 < (local_20 + 0); local_24 = local_24 + 1) {
            local_28 = ((local_24 * 100) / param_3) / 10;
            FUN_00405530(param_1 * 1 + local_24, param_2, param_1 * 1 + local_24, param_4 + param_2 + 1,
                local_28 + 0x17);
        }
    }
    if ((param_7 & 8) == 0) {
        FUN_00407de0(param_1 - 1, param_2 - 1, param_3 + param_1 + 1, param_4 + param_2 + 1, 0xca, 10, 0);
    }
    DAT_006dd4f8 = 0xb;
    if ((param_7 & 4) == 0) {
        if ((param_7 & 2) != 0) {
            sprintf(local_1c, &DAT_00717e3c, param_5);
        }
        else {
            sprintf(local_1c, s__d____00717e40, param_5);
        }
        if ((param_7 & 1) != 0) {
            FUN_004039a0(local_1c, param_3 + param_1 + 6, param_2, 0);
        }
        else {
            FUN_004039a0(local_1c, param_3 + param_1 + 0x3c, param_2, 0);
        }
    }
    DAT_006dd4f8 = (unsigned char)local_8;
}
