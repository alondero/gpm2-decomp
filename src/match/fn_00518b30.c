// MATCH: exact
// Oracle function at virtual address 0x00518b30. Workflow: docs/MATCHING.md

extern char DAT_00638d00[];
extern char DAT_00651b80[];
int FUN_00403340();

void FUN_00518b30()
{
    FUN_00403340("tcars16a.edy",DAT_00638d00,0xd000);
    FUN_00403340("tcars16b.edy",(char *)((int)&DAT_00638d00[0] + 0x36b0),0x36b0);
    FUN_00403340("race_30.edy",DAT_00651b80,0xf578);
}
