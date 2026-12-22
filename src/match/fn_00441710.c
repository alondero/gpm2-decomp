// MATCH: exact
// Oracle function at virtual address 0x00441710.

extern unsigned char DAT_006ad151;

int FUN_00441710(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x20; local_8++) {
        if ((char)(&DAT_006ad151)[local_8 * 0x4c] == param_1) {
            return local_8;
        }
    }
    return 0xe;
}
