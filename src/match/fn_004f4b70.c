// MATCH: exact
// Oracle function at virtual address 0x004f4b70.

extern unsigned char DAT_0058abc0;
int FUN_004f51e0(int param_1);

void FUN_004f4b70(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 7; local_8 = local_8 + 1) {
        if (*(int *)(&DAT_0058abc0 + local_8 * 0x555a) == param_1) {
            FUN_004f51e0(local_8);
        }
    }
}
