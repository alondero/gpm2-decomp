// MATCH: exact
// Oracle function at virtual address 0x004fb610. Written by tools/match_auto.py.

extern int DAT_006e932c;
extern int DAT_0071b614;
int FUN_00407550();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();
int FUN_004f7d80();
int FUN_004fb680();
int FUN_004fbbf0();

void FUN_004fb610()
{
    FUN_0044e0e0(FUN_004fb680, FUN_004fbbf0, FUN_00407550);
    FUN_0044e240(0, &DAT_0071b614, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044ead0(0);
    FUN_004f7d80(0, DAT_006e932c);
}
