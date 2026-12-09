// MATCH: exact
// Oracle function at virtual address 0x004eb8a0. Written by tools/match_auto.py.

extern int DAT_0071b150;
int FUN_00407550();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();
int FUN_004eb900();
int FUN_004ebcf0();
int FUN_004ec420();

void FUN_004eb8a0()
{
    FUN_004ec420();
    FUN_0044e0e0(FUN_004eb900, FUN_004ebcf0, FUN_00407550);
    FUN_0044e240(2, &DAT_0071b150, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    FUN_0044ead0(0);
}
