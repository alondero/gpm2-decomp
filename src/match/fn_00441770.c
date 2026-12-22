// MATCH: exact
// Oracle function at virtual address 0x00441770.

extern unsigned char DAT_0069d241;

int FUN_00441770(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x20; local_8 = local_8 + 1) {
        if ((char)(&DAT_0069d241)[local_8 * 0x4e] == param_1) {
            return local_8;
        }
    }
    return 0xe;
}
