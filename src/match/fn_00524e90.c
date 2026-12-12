// MATCH: exact
// Oracle function at virtual address 0x00524e90. Workflow: docs/MATCHING.md

extern int DAT_00690a00;
extern char DAT_006e8ef0;
extern int DAT_0071508c;
extern int DAT_00717610;
void FUN_00524f00();
void FUN_005250c0();

void FUN_00524e90()
{
    int pp;

    if (DAT_00717610 == 1) {
        if (DAT_006e8ef0 == 0xa) {
            pp = DAT_0071508c & 1;
        } else {
            pp = DAT_00690a00 & 1;
        }
        if (pp != 0) {
            FUN_00524f00(0);
            FUN_005250c0(1);
        }
    }
}
