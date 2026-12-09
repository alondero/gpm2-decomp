// MATCH: exact
// Oracle function at virtual address 0x0040fc10. Written by tools/match_auto.py.

extern int DAT_00715ad0;
extern int DAT_00715ad4;
int FUN_00405b30();
int FUN_00405c90();
int FUN_00405f00();
int FUN_00406770();
int FUN_0040fbc0();
int FUN_0040fda0();
int FUN_00410350();

void FUN_0040fc10()
{
    FUN_00405b30("Game Testers' Cheat Box!", 0x1c0, 0xfc, 0, FUN_00410350, FUN_0040fda0);
    FUN_00405c90(1);
    FUN_00405f00(0, "Develop Next Part", 0, 0x1e, 6, 0x72, 0xe, 0, 0x400);
    FUN_00405f00(0, "Develop All Parts", 0, 0x1e, 6, 0x66, 0xb, 0, 0x800);
    FUN_00405f00(0, "Build All Facilities", 0, 0x3c, 6, 0x61, 0x10, 0, 0x400);
    FUN_00405f00(0, "Unban all parts", 0, 0x3c, 6, 0x69, 0x11, 0, 0x800);
    FUN_00405f00(0, &DAT_00715ad0, 0x14, 0x78, 2, 0x2b, 0xe, 0, 0x10);
    FUN_00405f00(0, &DAT_00715ad4, 0x28, 0x78, 2, 0x2d, 0xe, 0, 8);
    FUN_00405f00(0, "Make Sponsors Like Me", 0, 0x5a, 6, 0x62, 1, 0, 0x400);
    FUN_00405f00(0, "Play All Waves", 0, 0x5a, 6, 0x65, 2, 0, 0x800);
    FUN_00405f00(0, "Improve Driver Aids", 0, 0x96, 6, 0x62, 1, 0, 0x400);
    FUN_00405f00(0, "Cheat Mode", 0, 0x96, 6, 0x65, 2, 0, 0x800);
    FUN_0040fbc0();
    FUN_00406770(0);
}
