// MATCH: exact
// Oracle function at virtual address 0x00535a00. Workflow: docs/MATCHING.md

extern int DAT_00548900[];
extern int DAT_005498f0[];
extern int DAT_0054a8a0[];
extern int DAT_0054bb60[];
extern int DAT_0054cb58;
extern int DAT_0054cf90[];
extern int DAT_0057b2ee;
void FUN_0050a3d0();
int FUN_00535870();
void FUN_00537b70();

void FUN_00535a00(void)
{
    int pp;
    int mm;
    int jj;

    if (DAT_0057b2ee != 0) {
        if (DAT_0057b2ee == 0x63 || DAT_0057b2ee == 1) {
            FUN_0050a3d0();
        }
    } else {
        return;
    }
    for (jj = 0; DAT_0054cb58 > (jj + 0); jj++) {
        mm = DAT_005498f0[jj];
        if (FUN_00535870(mm) != 0) {
        } else {
            DAT_0054cb58--;
            for (pp = jj; DAT_0054cb58 > (pp + 0); pp++) {
                DAT_005498f0[pp] = DAT_005498f0[pp + 1];
                DAT_00548900[pp] = DAT_00548900[pp + 1];
                DAT_0054a8a0[pp] = DAT_0054a8a0[pp + 1];
                DAT_0054bb60[pp] = DAT_0054bb60[pp + 1];
                DAT_0054cf90[pp] = DAT_0054cf90[pp + 1];
            }
            DAT_00548900[DAT_0054cb58] = 0;
            jj--;
        }
    }
    FUN_00537b70();
}
