// MATCH: exact
// Oracle function at virtual address 0x00527180. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_0069f61e[][3704];

int FUN_00527180(int param_1)
{
    int value;

    value = DAT_0069f61e[*(short *)(DAT_00638ba8 + param_1 * 0x606 + 0x24)]
                         [DAT_00638ba8[param_1 * 0x606 + 0x26]];
    if (DAT_00638ba8[param_1 * 0x606 + 0x26] == 3) {
        if (DAT_00638ba8[(param_1 - 1) * 0x606 + 0x514] >= 8) {
            value = ((unsigned char *)DAT_0069f61e)[*(short *)(DAT_00638ba8 + param_1 * 0x606 + 0x24) * 3704 + 1];
        } else if (DAT_00638ba8[(param_1 - 2) * 0x606 + 0x514] >= 8) {
            value = ((unsigned char *)DAT_0069f61e)[*(short *)(DAT_00638ba8 + param_1 * 0x606 + 0x24) * 3704];
        }
    }
    return value;
}
