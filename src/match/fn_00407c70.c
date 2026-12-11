// MATCH: exact
// Oracle function at virtual address 0x00407c70. Workflow: docs/MATCHING.md

extern int DAT_0069f4ec[];
extern char DAT_007152d8[];
void FUN_004a61e0();

void FUN_00407c70(int param_1)
{
    int pp;

    pp = 0x1f4;
    FUN_004a61e0(DAT_007152d8, DAT_0069f4ec[param_1 * 926], pp, 4, 7);
}
