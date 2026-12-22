// MATCH: exact
// Oracle function at virtual address 0x0049d120.

extern unsigned char DAT_0069f050;
extern unsigned char DAT_006b4780;
int FUN_0049d370(int param_1);

unsigned int FUN_0049d120(int param_1, int param_2)
{
    int local_c;
    unsigned char *p;

    p = &DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90;
    for (local_c = 0; local_c < 9; local_c = local_c + 1) {
        if (((FUN_0049d370(local_c) == 1) &&
            (((unsigned int)*(unsigned short *)(p + 0x14) & (1 << local_c)) != 0)) &&
            ((unsigned char)(&DAT_0069f050)[param_1 * 0xe78 + local_c] / 10 > (unsigned char)p[6] + 1)) {
            return 1;
        }
    }
    return 0;
}
