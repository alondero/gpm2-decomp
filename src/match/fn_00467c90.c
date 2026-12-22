// MATCH: exact
// Oracle function at virtual address 0x00467c90.

int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);

void FUN_00467c90(int param_1, int param_2, int param_3, int param_4, unsigned int param_5,
    unsigned int param_6, int param_7, int param_8, int param_9, int param_10)
{
    int local_8;
    int local_c;

    local_8 = param_9 - param_7;
    param_8 = param_8 - param_7;
    if (local_8 == 0) {
        local_8 = 1;
    }
    if (param_9 == 0) {
        param_9 = 1;
    }
    if (param_8 < 0) {
        param_8 = 0;
    }
    else if (param_9 < param_8) {
        param_8 = param_9;
    }
    local_c = ((param_8 + 0) * param_3) / local_8;
    if (param_10 != 0) {
        FUN_00427b70(param_1, param_2, param_3, param_4, param_5);
    }
    FUN_00427b70(param_1, param_2, local_c, param_4, param_6);
    FUN_00407de0(param_1, param_2, param_3 + param_1, param_4 + param_2, 10, 10, 0);
    FUN_00405530(param_1 + local_c, param_2, param_1 + local_c, param_4 + param_2, 10);
}
