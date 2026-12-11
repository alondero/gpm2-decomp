// MATCH: exact
// Oracle function at virtual address 0x004a63f0. Workflow: docs/MATCHING.md

extern char DAT_0069c874;
extern char DAT_0069eaf0[];
int FUN_004a6450(char, int, int, int);

char *FUN_004a63f0(int param_1, int param_2)
{
    FUN_004a6450(DAT_0069c874, DAT_0069eaf0, param_1, param_2);
    return DAT_0069eaf0;
}
