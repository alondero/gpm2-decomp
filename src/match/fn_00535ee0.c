// MATCH: exact
// Oracle function at virtual address 0x00535ee0.

extern char DAT_0054ccc4[];

int FUN_00535ee0(int param_1)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (*(int *)&DAT_0054ccc4[i * 70] == param_1) {
            break;
        }
    }
    return i;
}
