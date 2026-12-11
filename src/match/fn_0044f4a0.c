// MATCH: exact
// Oracle function at virtual address 0x0044f4a0. Workflow: docs/MATCHING.md

extern char DAT_00690a10[];
int strcpy();
void FUN_0044eb90();

void FUN_0044f4a0(int param_1, int param_2)
{
    strcpy(&DAT_00690a10[param_1 * 50], param_2);
    FUN_0044eb90(param_1, 0);
}
