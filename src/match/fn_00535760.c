// MATCH: exact
// Oracle function at virtual address 0x00535760. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0054cb58;
extern int DAT_00548900[];
extern int DAT_005498f0[];
extern int DAT_0054a8a0[];
extern int DAT_0054cf90[];
extern int DAT_0054bb60[];
int FUN_00535b30();

int FUN_00535760(int param_1, int param_2, int param_3, int param_4)
{
    int ii;
    int jj;

    if (DAT_0057b2e6 != 0) {
        return 0;
    }
    for (ii = 0; (ii + 0) < DAT_0054cb58; ii++) {
        jj = DAT_00548900[ii];
        if (DAT_005498f0[ii] != param_2) {
            goto next;
        }
        if (DAT_0054a8a0[ii] == param_1) {
            DAT_00548900[ii] = FUN_00535b30(ii);
            if (DAT_00548900[ii] != 0) {
                DAT_0054cf90[ii] = param_4;
                DAT_0054bb60[ii] = param_3;
                DAT_0054a8a0[ii] = param_1;
                DAT_005498f0[ii] = param_2;
            } else {
                DAT_00548900[ii] = jj;
                return 0;
            }
            return 1;
        }
next:
        goto after;
after:
        ;
    }
    return 0;
}
