// MATCH: exact
// Oracle function at virtual address 0x00402f30.

void FUN_00402f30(int *param_1, int screen, int param_3, int param_4)
{
    int pp;
    int mm;
    int b;
    int ww;
    int gg;

    gg = 0x280;
    ww = 0x27e;
    mm = param_1[2];
    if (mm > 0) {
        pp = (mm - 1 - param_3) * gg + screen;
    } else {
        pp = (param_3 + 0) * gg + screen;
    }
    for (b = 0; ww > (b + 0); b++) {
        *(char *)pp = (char)param_4;
        pp++;
    }
}
