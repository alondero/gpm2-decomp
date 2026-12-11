// MATCH: exact
// Oracle function at virtual address 0x004a63b0. Workflow: docs/MATCHING.md

extern char DAT_00697438;
extern char DAT_0069eb10[];
extern int DAT_00718b60;
int FUN_004a6450(char, int, int, int);

char *FUN_004a63b0(int param_1)
{
    FUN_004a6450(DAT_00697438, DAT_0069eb10, &DAT_00718b60, param_1);
    return DAT_0069eb10;
}
