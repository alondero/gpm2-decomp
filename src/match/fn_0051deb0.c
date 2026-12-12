// MATCH: exact
// Oracle function at virtual address 0x0051deb0. Workflow: docs/MATCHING.md

extern short DAT_00645fe4;
extern short DAT_0066d3c0[];
extern unsigned char DAT_0066e4e0[];
extern int DAT_0069eb3b[];
void FUN_0044e800();

void FUN_0051deb0(void)
{
    int pp;
    int mm;
    int jj;

    jj = 0;
    for (; jj < 3; jj++) {
        mm = 0;
        FUN_0044e800(0,0x52,jj * 21 + 0x78,0x258,0x14);
        pp = 0;
        for (; pp < 0xd; pp++) {
            if (*(unsigned char *)&DAT_0069eb3b[pp * 926] == 1) {
                mm |= 1 << pp;
            }
        }
        DAT_0066d3c0[jj] = mm;
    }
    jj = 0;
    for (; jj < 0x27; jj++) {
        DAT_0066e4e0[jj] = 7;
    }
    DAT_00645fe4 = 1;
}
