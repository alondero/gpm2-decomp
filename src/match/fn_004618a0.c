// MATCH: exact
// Oracle function at virtual address 0x004618a0. Written by tools/match_auto.py.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_006f7344;
int FUN_00403340();
int FUN_00461900();

void FUN_004618a0()
{
    DAT_0069c994 = 0;
    DAT_0069c998 = 9;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340("pitbutts.edy", DAT_006e8ed0, 0x7bc0);
    FUN_00403340("flasks.edy", DAT_006f7344, 0xa00);
    FUN_00461900();
}
