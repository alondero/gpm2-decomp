// MATCH: exact
// Oracle function at virtual address 0x004f58c0.

extern unsigned char DAT_0058abc0;
extern unsigned char DAT_0058abc8;

int FUN_004f58c0(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 7; local_8 = local_8 + 1) {
        if ((*(int *)(&DAT_0058abc8 + local_8 * 0x555a) != 0) &&
            (*(int *)(&DAT_0058abc0 + local_8 * 0x555a) == param_1)) {
            return local_8;
        }
    }
    return -1;
}
