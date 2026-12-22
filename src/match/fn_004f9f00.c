// MATCH: exact
// Oracle function at virtual address 0x004f9f00.

extern int DAT_006e8ed0;
extern int DAT_006dc704;
int load_file();
void FUN_004f9f40();

void FUN_004f9f00()
{
    DAT_006dc704 = DAT_006e8ed0 + 0x400;
    load_file("testbutt.edy", DAT_006dc704, 0xce40);
    FUN_004f9f40();
}
