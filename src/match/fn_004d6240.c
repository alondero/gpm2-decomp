// MATCH: exact
// Oracle function at virtual address 0x004d6240. Workflow: docs/MATCHING.md

extern int DAT_005c9490;
extern char DAT_005c94a0[];
void FUN_00506c40();
int memcpy();

void FUN_004d6240()
{
    char aa[64];

    *(int *)&aa[0] = 2;
    *(int *)&aa[4] = DAT_005c9490;
    memcpy(&aa[8], DAT_005c94a0, 0x30);
    FUN_00506c40(0xfe, 0, 0xfb, 0, aa, 0x40);
}
