// MATCH: exact
// Oracle function at virtual address 0x0044af20.

int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_0044b000(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    unsigned int local_c;
    unsigned int local_8;
    switch (param_5) {
    case 0:
        local_8 = 0xb;
        local_c = 10;
        param_5 = 0x700;
        break;
    case 1:
        local_8 = 0x14;
        local_c = 10;
        param_5 = 0x700;
        break;
    case 3:
        local_8 = 0xb;
        local_c = 10;
        param_5 = 0x700;
        break;
    }
    FUN_0044b000(param_1, param_2, param_3, param_4, param_5);
    FUN_00407de0(param_1, param_2, param_3 + param_1, param_4 + param_2, local_8, local_c, 0);
}
