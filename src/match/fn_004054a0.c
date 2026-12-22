// MATCH: exact
// Oracle function at virtual address 0x004054a0.

int FUN_004051f0(int param_1, int param_2);

void FUN_004054a0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int jj;
    int pp;
    int mm;

    jj = param_3 * 2;
    pp = jj - param_4 * 2;
    mm = jj - param_4;
    FUN_004051f0(param_1, param_2);
    while (param_4-- != 0) {
        if (0 <= mm) {
            param_1 = param_1 + param_5;
            mm = mm + pp;
        }
        else {
            mm = mm + jj;
        }
        param_2 = param_2 + 1;
        FUN_004051f0(param_1, param_2);
    }
}
