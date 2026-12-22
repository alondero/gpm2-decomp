// MATCH: exact
// Oracle function at virtual address 0x00535bb0.

extern char DAT_0054ccb0[];

int FUN_00535bb0()
{
    int i;

    for (i = 0; i < 4; i++) {
        if (DAT_0054ccb0[i * 70] != 0) {
            continue;
        } else {
            break;
        }
    }
    return i;
}
