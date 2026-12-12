// MATCH: exact
// Oracle function at virtual address 0x0050bb50. Workflow: docs/MATCHING.md

int FUN_0050bbd0();

int FUN_0050bb50(int param_1,int param_2)
{
    int pp;
    int mm;
    int jj;

    jj = 0;
    mm = param_2;
    for (; jj < 3; jj++) {
        if (param_2 == 2) {
            param_2 = 0;
        } else {
            param_2++;
        }
        pp = FUN_0050bbd0(param_1,param_2);
        param_2 = pp;
        if (mm != pp) {
            break;
        }
    }
    return param_2;
}
