// MATCH: exact
// Oracle function at virtual address 0x00465a70. Workflow: docs/MATCHING.md

extern int DAT_00715078;
extern int DAT_00717610;
extern int DAT_00695f04;

void FUN_00465a70()
{
    if (DAT_00715078 == 0x20) {
        DAT_00717610 = 8;
        (*(void (*)())DAT_00695f04)();
        DAT_00715078 = 0;
    }
}
