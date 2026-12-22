// MATCH: exact
// Oracle function at virtual address 0x0044fe20.

extern char DAT_00692fac;
extern int DAT_0071760c;
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00450010(int param_1);

void FUN_0044fe20(int param_1, int param_2)
{
    if ((param_1 >= 0) && (param_1 < DAT_0071760c)) {
        FUN_00450010(param_1);
        *(unsigned int *)(&DAT_00692fac + param_1 * 0x40) = *(unsigned int *)(&DAT_00692fac + param_1 * 0x40) | 2;
        if (param_2 != 0) {
            FUN_0044eb90(param_1, 0);
        }
        else {
            FUN_0044eb90(param_1, 4);
        }
    }
}
