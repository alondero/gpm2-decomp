// MATCH: exact
// Oracle function at virtual address 0x004f1c60.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb48;

int FUN_004f1c60(unsigned char param_1)
{
    int local_c;
    int local_8;

    local_8 = 0;
    for (local_c = 0; local_c < 0xd; local_c = local_c + 1) {
        if (((&DAT_0069eb3b)[local_c * 0xe78] != 2) &&
            ((&DAT_0069eb48)[local_c * 0xe78] == param_1)) {
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}
