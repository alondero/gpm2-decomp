// MATCH: exact
// Oracle function at virtual address 0x0050c2f0. Workflow: docs/MATCHING.md

extern short DAT_0066d26a;
extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_00680f90[];
extern unsigned char DAT_006907e0[];
void FUN_0045c0a0();
void FUN_004952d0();

void FUN_0050c2f0(void)
{
    struct {
        int ii;
        int jj;
        int rr;
        int tt;
    } f;

    f.ii = 0;
    FUN_0045c0a0(1);
    for (; (DAT_0066d26a + 0) > f.ii; f.ii++) {
        FUN_004952d0(f.ii);
        f.rr = *(short *)(DAT_00638ba8 + f.ii * 0x606 + 0x24);
        f.tt = DAT_00638ba8[f.ii * 0x606 + 0x26];
        for (f.jj = 0; f.jj < 6; f.jj++) {
            *(short *)(DAT_00638ba8 + f.ii * 0x606 + f.jj * 2 + 0x3a) =
                *(short *)(DAT_00680f90 + (f.jj + 0) * 2 + f.rr * 36 + f.tt * 12);
            *(short *)(DAT_00638ba8 + f.ii * 0x606 + f.jj * 2 + 0x2e) =
                *(short *)(DAT_006907e0 + (f.jj + 0) * 2 + f.rr * 36 + f.tt * 12);
        }
    }
}
