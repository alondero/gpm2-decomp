// MATCH: exact
// Oracle function at virtual address 0x004d7f00. Written by tools/match_auto.py.

extern int DAT_0069c99c;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_00705cf0;
int FUN_00403340();
int FUN_004d7f60();

void FUN_004d7f00()
{
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340("handfont.edy", &DAT_00705cf0, 0xe000);
    FUN_00403340("general.edy", DAT_006dc704, 0xb9a0);
    DAT_0069c99c = 0;
    FUN_004d7f60();
}
