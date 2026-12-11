// MATCH: exact
// Oracle function at virtual address 0x00402f30. Workflow: docs/MATCHING.md

void FUN_00402f30(int *param_1, int param_2, int param_3, int param_4)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;

    gg = 0x280;
    ww = 0x27e;
    mm = param_1[2];
    if (mm > 0) {
        pp = (mm - 1 - param_3) * gg + param_2;
    } else {
        pp = (param_3 + 0) * gg + param_2;
    }
    for (jj = 0; ww > (jj + 0); jj++) {
        *(char *)pp = (char)param_4;
        pp++;
    }
}
