// MATCH: exact
// Oracle function at virtual address 0x005207e0.

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0069eb3b;

void FUN_005207e0(int param_1)
{
    int i;
    unsigned int t;

    if ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 0) {
        for (i = 0; i < 4; i = i + 1) {
            t = (unsigned int)*(unsigned char *)((i * 1) + param_1 * 0x606 + 0x5e + DAT_00638ba8);
            if (t == 0xff) break;
            if (*(unsigned char *)((i * 1) + param_1 * 0x606 + 0x5e + DAT_00638ba8) >
                *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) break;
        }
        if ((t != 0xff) &&
            ((int)(t - *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) <= 0xa)) {
            for (; i < 3; i = i + 1) {
                *(unsigned char *)((i * 1) + param_1 * 0x606 + 0x5e + DAT_00638ba8) =
                    *(unsigned char *)(((i + 1) * 1) + param_1 * 0x606 + 0x5e + DAT_00638ba8);
            }
            *(unsigned char *)(param_1 * 0x606 + 0x61 + DAT_00638ba8) = 0xff;
        }
    }
}
