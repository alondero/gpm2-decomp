// MATCH: exact
// Oracle function at virtual address 0x005221f0. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern short DAT_00645ddc;
extern unsigned char *DAT_0067d820;

char FUN_005221f0(int car)
{
    char ok;
    ok = 1;
    DAT_00645ddc = DAT_0067d820[((*(short *)(DAT_00638ba8 + car * 0x606 + 2) + 3) * 640) +
        (*(short *)(DAT_00638ba8 + car * 0x606) - -3)];
    if (DAT_00645ddc < 0x60 || DAT_00645ddc > 0x75) {
        ok = 0;
    }
    DAT_00645ddc = DAT_0067d820[((*(short *)(DAT_00638ba8 + car * 0x606 + 2) - 3) * 640) +
        (*(short *)(DAT_00638ba8 + car * 0x606) - 3)];
    if (DAT_00645ddc < 0x60 || DAT_00645ddc > 0x75) {
        ok = 0;
    }
    return ok;
}
