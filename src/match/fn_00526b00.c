// MATCH: exact
// Oracle function at virtual address 0x00526b00. Workflow: docs/MATCHING.md

extern short DAT_00646046;
extern int DAT_006be744;
extern int DAT_006e8eec;
extern int DAT_006f734c;
void FUN_0044af20();
void FUN_00526b70();

void FUN_00526b00()
{
    int pp;

    FUN_0044af20(DAT_006e8eec + 0x12,DAT_006be744 + 0x22,DAT_006f734c - 0x24,0xeb,1);
    for (pp = 0; pp < DAT_00646046; pp++) {
        FUN_00526b70(pp,0);
    }
}
