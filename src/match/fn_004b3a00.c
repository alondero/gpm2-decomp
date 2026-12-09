// MATCH: exact
// Oracle function at virtual address 0x004b3a00. Written by tools/match_auto.py.

extern int DAT_0061b250;
extern int DAT_0061b258;
int FUN_004b38f0();
int FUN_004b81e0();
int strcpy();

void FUN_004b3a00()
{
    DAT_0061b258 = 0;
    DAT_0061b250 = 0;
    strcpy("none", "none");
    FUN_004b38f0();
    FUN_004b81e0("terminate_music");
}
