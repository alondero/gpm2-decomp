// MATCH: exact
// Oracle function at virtual address 0x004e2c60.

extern short DAT_0069cefa;
extern char DAT_006b47f4;

int FUN_004e2c60(int param_1, int param_2)
{
    int qq;

    qq = ((int)*(short *)(&DAT_006b47f4 + param_2 * 0x90 + param_1 * 0x1b0) - (int)DAT_0069cefa)
        / 10;
    if (qq >= 5) {
        return 1;
    }
    else {
        return 0;
    }
}
