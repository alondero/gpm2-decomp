// MATCH: exact
// Oracle function at virtual address 0x004f51e0.

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
int FUN_004f5250(int param_1);

void FUN_004f51e0(int param_1)
{
    if (((param_1 >= 0) && (*(int *)((int)&DAT_0058abcc + param_1 * 0x555a) != 0)) &&
        (*(int *)(&DAT_0058abc8 + param_1 * 0x555a) != 0)) {
        FUN_004f5250(param_1);
    }
}
