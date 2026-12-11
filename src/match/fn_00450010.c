// MATCH: exact
// Oracle function at virtual address 0x00450010. Workflow: docs/MATCHING.md

extern char DAT_006e8ef0;
extern char DAT_00692fac[];
extern char DAT_006e575c[];

void FUN_00450010(int param_1)
{
    if (param_1 != -1) {
        if (DAT_006e8ef0 == 0xb) {
            *(int *)&DAT_00692fac[param_1 * 64] |= 1;
        } else {
            *(int *)&DAT_006e575c[param_1 * 64] |= 1;
        }
    }
}
