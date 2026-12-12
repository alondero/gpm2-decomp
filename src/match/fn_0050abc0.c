// MATCH: exact
// Oracle function at virtual address 0x0050abc0. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00695f00;
int FUN_00481250();
void FUN_0050ac20();
int FUN_0050ac70();
int FUN_0052c400();

void FUN_0050abc0()
{
    if (DAT_0057b2ee != 0) {
        if (DAT_0057b2e6 == 0) {
            return;
        }
        if (DAT_00695f00 == (int)FUN_0052c400 || DAT_00695f00 == (int)FUN_00481250) {
            FUN_0050ac20();
        } else {
            FUN_0050ac70();
        }
    }
}
