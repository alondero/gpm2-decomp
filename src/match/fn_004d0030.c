// MATCH: exact
// Oracle function at virtual address 0x004d0030.

extern short DAT_006dc7e0;
int FUN_004cff40(int param_1, int param_2);

int FUN_004d0030(unsigned int param_1, int param_2)
{
    int local_c;
    unsigned int local_8;

    local_8 = 0;
    for (local_c = 0; local_c + 0 < param_2; local_c = local_c + 1) {
        local_8 = local_8 + FUN_004cff40((int)DAT_006dc7e0, 10);
    }
    return local_8;
}
