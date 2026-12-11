// MATCH: exact
// Oracle function at virtual address 0x00534e40. Workflow: docs/MATCHING.md

extern int DAT_0071c7fc;
int free();

void FUN_00534e40(int *param_1)
{
    free(*param_1);
    *param_1 = 0;
    DAT_0071c7fc--;
}
