// MATCH: exact
// Oracle function at virtual address 0x004f5770.

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
int FUN_004f5ec0(void);
int FUN_004f86d0(int param_1);
int FUN_004f8830(void);

void FUN_004f5770(int param_1)
{
    int iVar1;

    iVar1 = 1;
    if (((0 <= param_1) && (*(int *)((int)&DAT_0058abcc + param_1 * 0x555a) != 0)) &&
        (*(int *)(&DAT_0058abc8 + param_1 * 0x555a) != 0)) {
        if (FUN_004f86d0(param_1) == -1) {
            iVar1 = 0;
        }
        FUN_004f5ec0();
        if (iVar1 != 0) {
            FUN_004f8830();
        }
    }
}
