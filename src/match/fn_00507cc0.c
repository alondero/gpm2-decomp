// MATCH: exact
// Oracle function at virtual address 0x00507cc0. Workflow: docs/MATCHING.md

extern int DAT_0058abe0;
extern unsigned char DAT_0066dc37;
extern int DAT_00695f00;
extern char DAT_006e8ef0;
int FUN_00481250();
int FUN_0052c400();
void FUN_00507e90();
int FUN_00507d60();

int FUN_00507cc0(int param_1,int param_2,int param_3)
{
    FUN_00507e90();
    if (DAT_006e8ef0 == 0xa) {
        return 0;
    }
    if (DAT_0066dc37 != 0) {
        if (DAT_00695f00 == (int)FUN_0052c400 || DAT_0058abe0 == (int)FUN_0052c400 ||
            DAT_00695f00 == (int)FUN_00481250 || DAT_0058abe0 == (int)FUN_00481250) {
        } else {
            return 0;
        }
    }
    FUN_00507d60(param_1,param_2,param_3);
}
