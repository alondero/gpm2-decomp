// MATCH: exact
// Oracle function at virtual address 0x004ec1c0. Written by tools/match_auto.py.

extern int DAT_0071b168;
int FUN_00407550();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();
int FUN_004b3d40();
int FUN_004ec220();
int FUN_004ec2a0();

void FUN_004ec1c0()
{
    FUN_004b3d40(0);
    FUN_0044e0e0(FUN_004ec220, FUN_004ec2a0, FUN_00407550);
    FUN_0044e240(2, &DAT_0071b168, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    FUN_0044ead0(0);
}
