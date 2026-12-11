// MATCH: exact
// Oracle function at virtual address 0x004a6370. Workflow: docs/MATCHING.md

extern char DAT_00697438;
extern char DAT_0069eaf0[];
extern int DAT_00718b5c;
int FUN_004a6450(char, int, int, int);

char *FUN_004a6370(int param_1)
{
    FUN_004a6450(DAT_00697438, DAT_0069eaf0, &DAT_00718b5c, param_1);
    return DAT_0069eaf0;
}
