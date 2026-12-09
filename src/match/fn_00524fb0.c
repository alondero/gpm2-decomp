// MATCH: exact
// Oracle function at virtual address 0x00524fb0. Written by tools/match_auto.py.

extern char DAT_006dd4f8;
extern int DAT_0071c460;
extern int DAT_0071c464;
int FUN_004039a0();
int FUN_0040fba0();
int FUN_004126e0();
int FUN_005250f0();

void FUN_00524fb0()
{
    FUN_0040fba0(0xa);
    DAT_006dd4f8 = 11;
    FUN_004039a0("L: Speed", 3, 0x14, 0);
    FUN_004039a0("R: Speed", 3, 0x2d, 0);
    FUN_004039a0(&DAT_0071c460, 3, 0x73, 0);
    FUN_004039a0(&DAT_0071c464, 3, 0x91, 0);
    FUN_004126e0();
    FUN_005250f0(0);
}
