// MATCH: exact
// Oracle function at virtual address 0x004aa1c0. Written by tools/match_auto.py.

extern int DAT_006be738;
extern int DAT_006dc704;
extern int DAT_00718c78;
int FUN_00407550();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();
int FUN_004aa220();
int FUN_004aae50();

void FUN_004aa1c0()
{
    DAT_006dc704 = DAT_006be738;
    FUN_0044e0e0(FUN_004aa220, FUN_004aae50, FUN_00407550);
    FUN_0044e240(2, &DAT_00718c78, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    FUN_0044ead0(0);
}
