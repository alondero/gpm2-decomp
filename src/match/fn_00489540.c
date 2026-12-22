// MATCH: exact
// Oracle function at virtual address 0x00489540.

extern int DAT_00638ba8;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a1;
extern char DAT_006adb8b;
extern unsigned char DAT_006b47fa;
extern unsigned char DAT_006b4808;

unsigned int FUN_00489540(int param_1)
{
    if (!(((((((&DAT_0069f2a1)[*(short *)(param_1 * 0x606 - -0x24 + DAT_00638ba8) * 0xe78] == 0) &&
        ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 - -0x24 + DAT_00638ba8) * 0xe78] != 2)) &&
        (*(short *)(param_1 * 0x606 - -0x22 + DAT_00638ba8) != -1)) &&
        ((((*(unsigned char *)(param_1 * 0x606 - -0x26 + DAT_00638ba8) != 2 ||
        (*(unsigned char *)((param_1 - 2) * 0x606 - -0x514 + DAT_00638ba8) >= 8)) ||
        (*(unsigned char *)((param_1 - 1) * 0x606 - -0x514 + DAT_00638ba8) >= 8)) &&
        (((&DAT_006adb8b)[*(short *)(param_1 * 0x606 - -0x22 + DAT_00638ba8) * 0xae] == 0 &&
        (*(short *)(&DAT_006b47fa +
        *(short *)(param_1 * 0x606 - -0x24 + DAT_00638ba8) * 0x1b0 +
        (unsigned int)*(unsigned char *)(param_1 * 0x606 - -0x26 + DAT_00638ba8) * 0x90) != -1)))))) &&
        ((&DAT_006b4808)
        [*(short *)(param_1 * 0x606 - -0x24 + DAT_00638ba8) * 0x1b0 +
        (unsigned int)*(unsigned char *)(param_1 * 0x606 - -0x26 + DAT_00638ba8) * 0x90] != 0)))) {
        return 0;
    } else {
        return 1;
    }
}
