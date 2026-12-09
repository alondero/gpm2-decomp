// MATCH: exact
// Oracle function at virtual address 0x004ec960. Written by tools/match_auto.py.

extern char DAT_005b0ae0;
extern int DAT_005b0b04;
extern int DAT_006f7344;
extern int DAT_0071b18c;
int FUN_00403340();
int FUN_00407550();
int FUN_00407790();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();
int FUN_004ec9f0();
int FUN_004eca10();
int FUN_004eca40();
int FUN_004ecb70();

void FUN_004ec960()
{
    FUN_004eca40();
    DAT_005b0ae0 = 0;
    DAT_005b0b04 = 350;
    FUN_0044e0e0(FUN_004ec9f0, FUN_004eca10, FUN_00407550);
    FUN_0044e240(2, &DAT_0071b18c, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    FUN_0044ead0(0);
    FUN_00403340("resulcar.edy", DAT_006f7344, 0xf230);
    FUN_00407790(FUN_004ecb70, 0xf);
}
