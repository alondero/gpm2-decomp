// MATCH: exact
// Oracle function at virtual address 0x005181a0. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern int DAT_0058abe0;
extern char DAT_006510d0;
extern int DAT_0071be78;
int FUN_00481250();
int FUN_00517340();
void FUN_00518200();

void FUN_005181a0()
{
    if (DAT_0057b2ee != 0 && (DAT_0058abe0 != (int)FUN_00481250 || DAT_0071be78 != 0)) {
    } else {
        if (FUN_00517340() == 0) {
            DAT_006510d0 = 1;
            FUN_00518200();
        }
    }
}
