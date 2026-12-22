// MATCH: exact
// Oracle function at virtual address 0x00452350.

extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;

int FUN_00452350(unsigned int param_1)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0xd; local_c = local_c + 1) {
        if (((unsigned char)(&DAT_0069eb35)[local_c * 0xe78] == param_1) &&
            ((&DAT_0069eb3b)[local_c * 0xe78] != 2)) {
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}
