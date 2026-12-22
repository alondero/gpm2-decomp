// MATCH: exact
// Oracle function at virtual address 0x004f5810.

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;

unsigned int FUN_004f5810(int param_1)
{
    if ((((param_1 >= 0) && (param_1 < 7)) && (*(int *)((int)&DAT_0058abcc + param_1 * 0x555a) != 0))
        && (*(int *)(&DAT_0058abc8 + param_1 * 0x555a) != 0)) {
        return 1;
        goto end;
    }
    return 0;
end: ;
}
