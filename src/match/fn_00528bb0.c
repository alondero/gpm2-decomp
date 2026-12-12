// MATCH: exact
// Oracle function at virtual address 0x00528bb0. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;

void FUN_00528bb0(int car)
{
    if (*(short *)(DAT_00638ba8 + car * 0x606 + 0x64) == 0) {
        *(short *)(DAT_00638ba8 + car * 0x606 + 0x64) = 1;
    }
    if (*(short *)(DAT_00638ba8 + car * 0x606 + 0x64) < 0) {
        *(short *)(DAT_00638ba8 + car * 0x606 + 0x64) = 0x2f;
    }
    if (*(short *)(DAT_00638ba8 + car * 0x606 + 0x64) > 0xc8) {
        *(short *)(DAT_00638ba8 + car * 0x606 + 0x64) = 0xc8;
    }
}
