// MATCH: exact
// Oracle function at virtual address 0x004416b0.

extern unsigned char DAT_006ac4e1;

int FUN_004416b0(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x20; local_8++) {
        if ((char)(&DAT_006ac4e1)[local_8 * 0x4c] == param_1) {
            return local_8;
        }
    }
    return 0xe;
}
