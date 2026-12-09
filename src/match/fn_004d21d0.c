// MATCH: exact
// Oracle function at virtual address 0x004d21d0. Written by tools/match_auto.py.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_00713cf0;
int FUN_00403340();
int FUN_0045c0a0();
int FUN_004d2240();

void FUN_004d21d0()
{
    DAT_006dc704 = DAT_006e8ed0;
    DAT_0069c994 = 0;
    DAT_0069c998 = 0;
    FUN_00403340("opt13but.edy", DAT_00713cf0, 0xc78);
    FUN_00403340("general.edy", DAT_006e8ed0, 0x14a0);
    FUN_004d2240();
    FUN_0045c0a0(0);
}
