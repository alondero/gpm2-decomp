// MATCH: exact
// Oracle function at virtual address 0x00524f00. Workflow: docs/MATCHING.md

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern int DAT_006be730;
extern int DAT_006be734;
int FUN_00524aa0();
void FUN_00524cf0();
void FUN_00525030();

void FUN_00524f00(int param_1)
{
    int pp;
    int mm;

    pp = FUN_00524aa0(DAT_006be730,DAT_006be734);
    if (pp != -1) {
        if (param_1 == 0) {
            DAT_0054dfac = pp;
        } else {
            DAT_0054dfc8 = pp;
        }
        if (DAT_0054dfc8 < DAT_0054dfac) {
            mm = DAT_0054dfac;
            DAT_0054dfac = DAT_0054dfc8;
            DAT_0054dfc8 = mm;
        }
        FUN_00524cf0(1);
        FUN_00525030();
    }
}
