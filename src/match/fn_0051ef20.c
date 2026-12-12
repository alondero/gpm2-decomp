// MATCH: exact
// Oracle function at virtual address 0x0051ef20. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;

int FUN_0051ef20(int car)
{
    if (*(short *)(DAT_00638ba8 + car * 0x606 + 6) == 0x87) {
        return 0;
    }
    if (*(short *)(DAT_00638ba8 + car * 0x606 + 6) == 0x82) {
        return 0;
    }
    if (*(short *)(DAT_00638ba8 + car * 0x606 + 6) == 0x8d) {
        return 0;
    }
    if (*(short *)(DAT_00638ba8 + car * 0x606 + 6) == 0x8e) {
        return 0;
    }
    return 1;
}
