// MATCH: exact
// Oracle function at virtual address 0x0050cc30. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_00638a40[];

void FUN_0050cc30(void)
{
    int pp;

    for (pp = 0; pp < 0x27; pp++) {
        *(short *)(DAT_00638a40 + pp * 8) = *(short *)(DAT_00638ba8 + pp * 0x606 + 0x4f4);
        *(short *)(DAT_00638a40 + pp * 8 + 2) = *(short *)(DAT_00638ba8 + pp * 0x606 + 0x4f6);
        *(short *)(DAT_00638a40 + pp * 8 + 4) = *(short *)(DAT_00638ba8 + pp * 0x606 + 0x4f8);
        *(short *)(DAT_00638a40 + pp * 8 + 6) = DAT_00638ba8[pp * 0x606 + 0x505];
        if (DAT_00638ba8[pp * 0x606 + 0x514] >= 8 || DAT_00638ba8[pp * 0x606 + 0x21] < 1) {
            *(short *)(DAT_00638a40 + pp * 8) = 0x270f;
            *(short *)(DAT_00638a40 + pp * 8 + 2) = 0x270f;
            *(short *)(DAT_00638a40 + pp * 8 + 4) = 0x270f;
        }
    }
}
