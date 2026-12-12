// MATCH: exact
// Oracle function at virtual address 0x00538730. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
void FUN_00538940();
int FUN_00537f10();
int FUN_005384a0();

int FUN_00538730()
{
    int pp;
    int mm;

    FUN_00538940();
    pp = FUN_00537f10();
    DAT_0057b2ee = 0;
    DAT_0057b2ea = 0;
    if (DAT_0057b2e6 != 0) {
        return 1;
    }
    mm = FUN_005384a0();
    if (pp < 0 || mm < 0) {
        return 0;
    }
    return 1;
}
