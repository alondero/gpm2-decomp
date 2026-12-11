// MATCH: exact
// Oracle function at virtual address 0x005094c0. Workflow: docs/MATCHING.md

extern int DAT_0057b3c8;
extern int DAT_0055dbcc;

void FUN_005094c0(int param_1, int param_2)
{
    DAT_0057b3c8 = param_1 / 10;
    DAT_0055dbcc = param_2 / 10;
}
