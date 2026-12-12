// MATCH: exact
// Oracle function at virtual address 0x00516ca0. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern signed char DAT_00645fca;
extern unsigned char DAT_0066dc37;
extern signed char DAT_0067db2b;
extern unsigned char DAT_006b479a[];

void FUN_00516ca0(int record)
{
    DAT_00638ba8[record * 0x606 + 0x5a1] = 0x61;
    if (DAT_0066dc37 == 5 && DAT_0067db2b != 0 && DAT_00645fca != 0) {
        *(short *)&DAT_006b479a[DAT_00638ba8[record * 0x606 + 0x26] * 0x90 +
            *(short *)(DAT_00638ba8 + record * 0x606 + 0x24) * 0x1b0] = 0x5a;
    }
}
