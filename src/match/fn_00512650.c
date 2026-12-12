// MATCH: exact
// Oracle function at virtual address 0x00512650. Workflow: docs/MATCHING.md

extern unsigned char DAT_0066dc37;
extern int DAT_00695f00;
extern char DAT_006e8ef0;
int FUN_00481250();
void FUN_0049d850();
void FUN_00482840();
void FUN_004039a0();
void FUN_0044d6a0();

void FUN_00512650(int param_1)
{
    int pp;

    pp = 0x1b6;
    if (DAT_00695f00 == (int)FUN_00481250) {
        if (DAT_006e8ef0 == 0xb) {
            FUN_0049d850(0x23,pp,0x87,0x10);
            if (DAT_0066dc37 == 2) {
                FUN_00482840(0x200,0);
            }
            FUN_004039a0(param_1,0x23,pp,0);
            FUN_0044d6a0(0x23,pp,0x87,0x12);
        }
    }
}
