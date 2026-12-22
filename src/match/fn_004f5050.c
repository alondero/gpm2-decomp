// MATCH: exact
// Oracle function at virtual address 0x004f5050.

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
int FUN_004f50e0(int param_1);

void FUN_004f5050(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 7; local_8 = local_8 + 1) {
        if ((*(int *)((int)&DAT_0058abcc + local_8 * 0x555a) != 0) &&
            (*(int *)(&DAT_0058abc8 + local_8 * 0x555a) != 0)) {
            FUN_004f50e0(local_8);
            return;
        }
    }
}
