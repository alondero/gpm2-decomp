// MATCH: exact
// Oracle function at virtual address 0x004eebf0. Written by tools/match_auto.py.

extern int DAT_005b0238;
extern int DAT_0071b208;
int FUN_00407550();
int FUN_00407790();
int FUN_0044e0e0();
int FUN_0044e7c0();
int FUN_0044ead0();
int FUN_004a2100();
int FUN_004eec70();
int FUN_004eede0();
int FUN_004eeec0();

void FUN_004eebf0()
{
    DAT_0071b208 = 1;
    DAT_005b0238 = 3;
    FUN_004eede0();
    FUN_004a2100(FUN_00407550);
    FUN_0044e0e0(FUN_004eeec0, FUN_004eec70, FUN_004eec70);
    FUN_0044e7c0(2, 0, 0, 0x280, 0x1cc, 0x20);
    FUN_0044ead0(0);
    FUN_00407790(FUN_004eeec0, 1);
}
