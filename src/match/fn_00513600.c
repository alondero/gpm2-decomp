// MATCH: exact
// Oracle function at virtual address 0x00513600. Workflow: docs/MATCHING.md

extern int DAT_0054dfa4;
extern int DAT_0054dfc0;
extern int DAT_0054dfc4;
extern int DAT_0054dfcc;
extern int DAT_00638ba8;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
int FUN_0050bbd0();
int FUN_004a1f20();
void FUN_00489940();

void FUN_00513600(int param_1,int param_2,int param_3)
{
    DAT_0069c994 = param_1;
    DAT_0069c998 = FUN_0050bbd0(param_1,param_2);
    DAT_0069c99c = FUN_004a1f20(param_2,param_1);
    FUN_00489940(DAT_0069c99c);
    DAT_0054dfcc = param_1;
    DAT_0054dfc4 = param_2;
    DAT_0054dfc0 = param_3;
    DAT_0054dfa4 = *(unsigned char *)(DAT_00638ba8 + DAT_0069c99c * 1542 + 0x511);
}
