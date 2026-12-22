// MATCH: exact
// Oracle function at virtual address 0x00460130.

extern unsigned char DAT_006b2250;
int FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);

int FUN_00460130(unsigned int param_1, unsigned int param_2)
{
    int local_c;
    int local_8;

    local_8 = 0;
    local_c = 0;
    for (local_c = 0; local_c < 0x13; local_c = local_c + 1) {
        local_8 = local_8 + *(int *)(&DAT_006b2250 + (FUN_00456dc0(param_1, param_2, local_c, 0, 2) + local_c * 0x10) * 6);
    }
    return local_8;
}
