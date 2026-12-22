// MATCH: exact
// Oracle function at virtual address 0x004522f0.

extern unsigned char DAT_0069eb35;

int FUN_004522f0(int param_1, unsigned int param_2)
{
    int local_4;

    local_4 = 0;
    if ((unsigned char)(&DAT_0069eb35)[param_1 * 0xe78] == param_2) {
        return 1;
    }
    else {
        return 0;
    }
}
