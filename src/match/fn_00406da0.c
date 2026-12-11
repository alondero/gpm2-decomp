// MATCH: exact
// Oracle function at virtual address 0x00406da0. Workflow: docs/MATCHING.md

extern char DAT_006dd500[];
int strcpy();
void FUN_00406830();

void FUN_00406da0(int param_1, int param_2)
{
    strcpy(&DAT_006dd500[param_1 * 50], param_2);
    FUN_00406830(param_1, 0);
}
