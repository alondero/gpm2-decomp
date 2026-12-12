// MATCH: exact
// Oracle function at virtual address 0x005130a0. Workflow: docs/MATCHING.md

extern unsigned char DAT_00638b80[];
extern short DAT_00645d00;
extern unsigned char DAT_00645db0[];
extern unsigned char DAT_00645e40[];
extern unsigned char DAT_0066e510[];
void FUN_00512530();

void FUN_005130a0()
{
    if (DAT_00638b80[0 + DAT_00645d00] == DAT_0066e510[DAT_00645d00]) {
    } else {
        FUN_00512530(1,DAT_00645e40[DAT_00645db0[DAT_00645d00] + DAT_00645d00 * 10] + 0x3e8);
    }
}
