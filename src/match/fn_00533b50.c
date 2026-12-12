// MATCH: exact
// Oracle function at virtual address 0x00533b50. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
int FUN_00506c40();

void FUN_00533b50()
{
    int pp;
    int mm;

    if (DAT_0057b2ee != 0) {
        mm = 6;
        pp = 0;
        FUN_00506c40(0x1d, 0, 0xfe, 0, &mm, 8);
    }
}
