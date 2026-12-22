// MATCH: exact
// Oracle function at virtual address 0x004d14f0.

extern unsigned char DAT_006b491a;
extern unsigned char DAT_006b4928;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

unsigned int FUN_004d14f0(int param_1)
{
    if (FUN_004417d0(param_1, 2) == 0) {
        return 0;
    }
    if (*(short *)(&DAT_006b491a + param_1 * 0x1b0) < 0) {
        return 0;
    }
    if ((unsigned int)(unsigned char)(&DAT_006b4928)[param_1 * 0x1b0] == 0) {
        return 0;
    }
    return 1;
}
