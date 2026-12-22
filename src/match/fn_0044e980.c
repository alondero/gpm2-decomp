// MATCH: exact
// Oracle function at virtual address 0x0044e980.

extern int control_count;
extern char DAT_00692f70[];
void FUN_0044e800();

void FUN_0044e980(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    FUN_0044e800(param_1, param_2, param_3, param_4, param_5);
    *(int *)&DAT_00692f70[(control_count - 1) * 64] = 9;
}
