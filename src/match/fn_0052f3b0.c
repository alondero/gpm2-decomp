// MATCH: exact
// Oracle function at virtual address 0x0052f3b0.

int FUN_00411d80();
int FUN_00427b70();
int show_area();
int FUN_0044ead0();
int FUN_004875a0();

void FUN_0052f3b0()
{
    FUN_00427b70(0x115, 0x25, 0x140, 0xc8, 0xa);
    show_area(0x115, 0x25, 0x140, 0xc8);
    FUN_00411d80("dumgame.pcx", 0x104);
    FUN_0044ead0(0);
    FUN_004875a0();
}
