// MATCH: exact
// Oracle function at virtual address 0x0051f690. Workflow: docs/MATCHING.md

extern int DAT_0054dfb0;
extern int DAT_0054e134;
extern signed char DAT_00645de0[];
extern unsigned char *DAT_00638ba8;
extern unsigned short DAT_00638bb0[];
void FUN_0051f4e0();

void FUN_0051f690(void)
{
    int ii;
    int jj;

    DAT_0054dfb0 = 0;
    for (ii = 0; ii < 0x27; ii++) {
        if (DAT_00645de0[ii] == 1) {
            DAT_0054dfb0 = 1;
            DAT_0054e134 = ii;
            *(short *)(DAT_00638ba8 + ii * 0x606 + 6) = 0x85;
            *(short *)(DAT_00638ba8 + ii * 0x606 + 0x64) = 0x10e;
            jj = 0x82;
            *(short *)(DAT_00638ba8 + ii * 0x606 + 4) = DAT_00638bb0[jj];
            jj++;
            FUN_0051f4e0(ii, 0xa);
            *(short *)(DAT_00638ba8 + ii * 0x606 + 0x1a) = 1;
            DAT_00638ba8[ii * 0x606 + 0x21] = 1;
        }
    }
}
