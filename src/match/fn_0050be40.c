// MATCH: exact
// Oracle function at virtual address 0x0050be40. Workflow: docs/MATCHING.md

extern short DAT_00638cf0;
extern short DAT_00645d00;
extern short DAT_0067db2c;
extern int DAT_0069c994;
extern int DAT_0069c998;
int FUN_004a1f20();
int FUN_0050bb50();

void FUN_0050be40(int param_1)
{
    DAT_0069c998 = FUN_0050bb50(param_1, 2);
    DAT_0067db2c = DAT_0069c998;
    DAT_0069c994 = param_1;
    DAT_00638cf0 = DAT_0069c994;
    DAT_00645d00 = param_1 * 3;
    DAT_00645d00 = FUN_004a1f20(DAT_0069c998, DAT_0069c994);
}
