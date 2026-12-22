// MATCH: exact
// Oracle function at virtual address 0x004ab610.

extern unsigned char DAT_0069eb3b;

int FUN_004ab610(void)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0xd; local_c = local_c + 1) {
        if ((&DAT_0069eb3b)[local_c * 0xe78] == 1) {
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}
