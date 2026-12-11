// MATCH: exact
// Oracle function at virtual address 0x005353e0. Workflow: docs/MATCHING.md

extern int DAT_0054cb58;
extern char DAT_0071c800;
int sprintf();
void FUN_00509a90();

void __stdcall FUN_005353e0(int param_1, int param_2, int param_3, int param_4)
{
    char aa[100];

    sprintf(aa, "q_dde_ptr = %d", DAT_0054cb58);
    FUN_00509a90(aa);
    DAT_0071c800 = 1;
}
