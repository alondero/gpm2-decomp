// MATCH: exact
// Oracle function at virtual address 0x004c3bb0.

extern unsigned char DAT_0069f2a6;

int FUN_004c3bb0(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8++) {
        if ((unsigned char)(&DAT_0069f2a6)[local_8 * 0xe78] == param_1) {
            return local_8;
        }
    }
}
