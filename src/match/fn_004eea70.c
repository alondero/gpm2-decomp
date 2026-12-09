// MATCH: exact
// Oracle function at virtual address 0x004eea70. Written by tools/match_auto.py.

int FUN_00407550();
int FUN_00407730();
int FUN_0044e0e0();
int FUN_0044e7c0();
int FUN_0044ead0();
int FUN_004a2100();
int FUN_004eead0();

void FUN_004eea70()
{
    FUN_004a2100(FUN_00407550);
    FUN_0044e0e0(FUN_004eead0, FUN_00407730, FUN_00407550);
    FUN_0044e7c0(2, 0, 0, 0x280, 0x1cc, 0x20);
    FUN_0044ead0(0);
    FUN_004eead0();
}
