// MATCH: exact
// Oracle function at virtual address 0x004fa1c0. Workflow: docs/MATCHING.md

extern int DAT_00715078;
extern int DAT_00717610;
extern int DAT_00695f04;
int FUN_00450060();

void FUN_004fa1c0()
{
    if (DAT_00715078 == 0x20) {
        if (FUN_00450060(8) == 0) {
            DAT_00717610 = 8;
            (*(void (*)())DAT_00695f04)();
            DAT_00715078 = 0;
        }
    }
}
