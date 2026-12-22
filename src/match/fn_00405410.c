// MATCH: exact
// Oracle function at virtual address 0x00405410.

int FUN_004051f0(int param_1, int param_2);

void FUN_00405410(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int jj;
    int mm;
    int pp;

    jj = param_4 * 2;
    mm = jj - param_3 * 2;
    pp = jj - param_3;
    FUN_004051f0(param_1, param_2);
    while (param_3-- != 0) {
        if (0 <= pp) {
            param_2 = param_2 + 1;
            pp = pp + mm;
        }
        else {
            pp = pp + jj;
        }
        param_1 = param_1 + param_5;
        FUN_004051f0(param_1, param_2);
    }
}
