// MATCH: exact
// Oracle function at virtual address 0x00462e60. Workflow: docs/MATCHING.md

extern char DAT_006909da;
void FUN_00462e80();

void FUN_00462e60(char param_1)
{
    DAT_006909da = param_1;
    FUN_00462e80();
}
