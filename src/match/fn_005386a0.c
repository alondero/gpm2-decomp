// MATCH: exact
// Oracle function at virtual address 0x005386a0. Workflow: docs/MATCHING.md

extern char DAT_005487c0[];
extern int DAT_00548778;
extern int DAT_005487d0;
extern char DAT_005487d4;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern int DAT_0071eaa4;
int FUN_00537f50();
void FUN_00538980();

int FUN_005386a0()
{
    int pp;

    DAT_005487d4 = 0;
    DAT_0057b2ea = 0;
    DAT_0071eaa4 = 0;
    DAT_0057b2ea = 0;
    DAT_005487d0 = 0;
    DAT_00548778 = (int)DAT_005487c0;
    pp = FUN_00537f50(DAT_005487c0);
    if (pp < 0) {
        return 0;
    }
    FUN_00538980(0);
    DAT_0057b2ee = 2;
    return 1;
}
