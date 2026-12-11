// MATCH: exact
// Oracle function at virtual address 0x004c3dc0. Workflow: docs/MATCHING.md

extern char DAT_005ca098;
extern char DAT_005ca008;
extern char DAT_005ca094;
void FUN_0050ab30();
void FUN_004c3df0();

void FUN_004c3dc0()
{
    FUN_0050ab30();
    DAT_005ca008 = DAT_005ca098;
    *(int *)&DAT_005ca098 = 0;
    DAT_005ca094 = 0xff;
    FUN_004c3df0();
}
