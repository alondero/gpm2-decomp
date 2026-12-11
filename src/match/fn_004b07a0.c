// MATCH: exact
// Oracle function at virtual address 0x004b07a0. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern short DAT_00645d00;
extern unsigned char DAT_006adb22[];

void FUN_004b07a0()
{
    int pp;

    pp = DAT_006adb22[*(short *)(DAT_00638ba8 + DAT_00645d00 * 0x606 + 0x22) * 174];
}
