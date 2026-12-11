// MATCH: exact
// Oracle function at virtual address 0x004432a0. Workflow: docs/MATCHING.md

int sprintf();
void FUN_004433b0();

void FUN_004432a0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    char aa[20];

    sprintf(aa, "%d", param_1);
    FUN_004433b0(aa, param_2, param_3, param_4, param_5);
    return;
}
