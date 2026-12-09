// MATCH: exact
// Oracle function at virtual address 0x00410200. Written by tools/match_auto.py.

extern char DAT_006ba6f0;
extern int DAT_00715bac;
extern int DAT_00715bb0;
int FUN_00405b30();
int FUN_00405c90();
int FUN_00405f00();
int FUN_00406770();
int FUN_0040fda0();
int FUN_00410350();

void FUN_00410200()
{
    DAT_006ba6f0 = 0;
    FUN_00405b30("Game Testers' Cheat Box!", 0x1c0, 0x11c, 0, FUN_00410350, FUN_0040fda0);
    FUN_00405c90(1);
    FUN_00405f00(0, "Game Without Rules", 0, 0x1e, 6, 0x72, 0, 0, 0x400);
    FUN_00405f00(0, "Build All Facilities", 0, 0x1e, 6, 0x66, 0, 0, 0x800);
    FUN_00405f00(0, "Inc All Driver Aids (you)", 0, 0x3c, 6, 0x61, 0, 0, 0x400);
    FUN_00405f00(0, "Inc All Driver Aids (all)", 0, 0x3c, 6, 0x69, 0, 0, 0x800);
    FUN_00405f00(0, &DAT_00715bac, 0x14, 0x5a, 2, 0x2b, 0xe, 0, 0x10);
    FUN_00405f00(0, &DAT_00715bb0, 0x28, 0x5a, 2, 0x2d, 0xe, 0, 8);
    FUN_00405f00(0, "Bespoke Internals", 0, 0x78, 6, 0x62, 0, 0, 0x400);
    FUN_00405f00(0, "Bespoke Externals", 0, 0x78, 6, 0x65, 0, 0, 0x800);
    FUN_00406770(0);
}
