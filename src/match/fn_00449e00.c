// MATCH: exact
// Oracle function at virtual address 0x00449e00. Written by tools/match_auto.py.

extern char DAT_0069c8c4;
extern char DAT_0069c8cc;
int FUN_0040fba0();
int FUN_004126e0();
int FUN_00449e50();
int FUN_0044d6a0();

void FUN_00449e00()
{
    FUN_0040fba0(0xa);
    FUN_004126e0();
    FUN_0044d6a0(0, 0, 0x280, 0x1cc);
    DAT_0069c8c4 = 0;
    DAT_0069c8cc = 0;
    FUN_00449e50();
}
