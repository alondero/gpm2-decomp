// MATCH: exact
// Oracle function at virtual address 0x0044e780. Workflow: docs/MATCHING.md

extern int DAT_0071760c;
extern char DAT_00692f70[];
void FUN_0044e7c0();

void FUN_0044e780(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    FUN_0044e7c0(param_1, param_2, param_3, param_4, param_5, param_6);
    *(int *)&DAT_00692f70[(DAT_0071760c - 1) * 64] = 0xb;
}
