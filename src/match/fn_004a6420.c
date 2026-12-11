// MATCH: exact
// Oracle function at virtual address 0x004a6420. Workflow: docs/MATCHING.md

extern char DAT_0069c874;
extern char DAT_0069eb10[];
int FUN_004a6450(char, int, int, int);

char *FUN_004a6420(int param_1, int param_2)
{
    FUN_004a6450(DAT_0069c874, DAT_0069eb10, param_1, param_2);
    return DAT_0069eb10;
}
