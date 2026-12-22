// MATCH: exact
// Oracle function at virtual address 0x0050be40.

extern short DAT_00638cf0;
extern short focus_car;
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
    focus_car = param_1 * 3;
    focus_car = FUN_004a1f20(DAT_0069c998, DAT_0069c994);
}
