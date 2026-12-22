// MATCH: exact
// Oracle function at virtual address 0x0044ff50.

extern unsigned char DAT_00692f9c;
extern int DAT_0071760c;

int FUN_0044ff50(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < DAT_0071760c; local_8 = local_8 + 1) {
        if (*(int *)(&DAT_00692f9c + local_8 * 0x40) == param_1) {
            return local_8;
        }
    }
    return -1;
}
