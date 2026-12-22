// MATCH: exact
// Oracle function at virtual address 0x0042ae80.

extern unsigned char DAT_0069eee4;
int FUN_0042ae40(int param_1, int param_2);

unsigned int FUN_0042ae80(int param_1, int param_2)
{
    if (FUN_0042ae40(param_1, param_2) != 0) {
        return (unsigned int)(unsigned char)(&DAT_0069eee4)[(param_2 + 4) * 0x34 + param_1 * 0xe78];
    }
    else {
        return 0xffffffff;
    }
}
