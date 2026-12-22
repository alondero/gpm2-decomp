// MATCH: exact
// Oracle function at virtual address 0x004cf360.

extern unsigned char DAT_0069eb3b;

int FUN_004cf360(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if ((&DAT_0069eb3b)[local_8 * 0xe78] == '') {
            return local_8;
        }
    }
    return -1;
}
