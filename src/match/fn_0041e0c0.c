// MATCH: exact
// Oracle function at virtual address 0x0041e0c0.

extern char DAT_0069d25e[];
extern char DAT_0069d268[];
extern char DAT_006ac4fc[];
extern char DAT_006ac506[];
extern char DAT_006ad16c[];
extern char DAT_006ad176[];
extern char DAT_006b3d4c[];
extern char DAT_006b3d56[];
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();

int FUN_0041e0c0(int param_1, int param_2)
{
    int local_c_g;
    int local_8;
    int local_4_l;

    local_c_g = FUN_00441650(param_1);
    local_8 = 0;
    local_4_l = 0;
    switch (param_2) {
    case 5:
        local_c_g = FUN_004416b0(param_1);
        break;
    case 6:
        local_c_g = FUN_00441710(param_1);
        break;
    case 7:
        local_c_g = FUN_00441770(param_1);
        break;
    }
    for (; local_8 < 5; local_8++) {
        switch (param_2) {
        case 4:
            local_4_l += *(short *)(DAT_006b3d4c + local_c_g * 0x4c + local_8 * 2) * *(int *)(DAT_006b3d56 + local_c_g * 0x4c + local_8 * 4);
            break;
        case 5:
            local_4_l += *(short *)(DAT_006ac4fc + local_c_g * 0x4c + local_8 * 2) * *(int *)(DAT_006ac506 + local_c_g * 0x4c + local_8 * 4);
            break;
        case 6:
            local_4_l += ((int *)(DAT_006ad176 + local_c_g * 0x4c))[local_8] * *(short *)(DAT_006ad16c + local_c_g * 0x4c + local_8 * 2);
            break;
        case 7:
            local_4_l += *(short *)(DAT_0069d25e + local_c_g * 0x4e + local_8 * 2) * *(int *)(DAT_0069d268 + local_c_g * 0x4e + local_8 * 4);
            break;
        }
    }
    return local_4_l;
}
