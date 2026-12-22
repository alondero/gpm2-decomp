// MATCH: exact
// Oracle function at virtual address 0x004e7850.

unsigned int FUN_004e7850(int param_1, unsigned char param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < *(short *)(param_1 + 0x3660); local_8 = local_8 + 1) {
        if (*(short *)(local_8 * 0xf0 + 0xe6 + param_1) == param_2) {
            return 0;
        }
    }
    return 1;
}
