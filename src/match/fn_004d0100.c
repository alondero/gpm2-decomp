// MATCH: exact
// Oracle function at virtual address 0x004d0100. Written by tools/match_auto.py.

extern int DAT_006dc704;
extern int DAT_006e8ed0;
int FUN_00403340();
int FUN_004d0300();

void FUN_004d0100()
{
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340("chasbutt.edy", DAT_006dc704, 0x2940);
    FUN_004d0300();
}
