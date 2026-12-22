// MATCH: exact
// Oracle function at virtual address 0x004bf8a0.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
unsigned int FUN_0042af30(unsigned int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int rand();

void FUN_004bf8a0(void)
{
    struct {
        int inner1;
        int inner2;
        int dead;
        int outer;
    } f;

    for (f.outer = 0; f.outer < 0x4e; f.outer = f.outer + 1) {
        if ((FUN_0042af30(f.outer) == 0) &&
            ((&DAT_0069eb3b)[(unsigned int)(unsigned char)(&DAT_006adb21)[f.outer * 0xae] * 0xe78] == 0) &&
            ((unsigned char)(&DAT_006adb29)[f.outer * 0xae] <= 1)) {
            if ((unsigned int)((rand() * 3) / 0x7fff) >= 0) {} goto scan;
            f.dead = 0x4e;
            goto scan_end;
        scan:
            for (f.inner1 = 0; f.inner1 < 0xd; f.inner1 = f.inner1 + 1) {
                for (f.inner2 = 0; f.inner2 < 3; f.inner2 = f.inner2 + 1) {
                    if (FUN_004417d0(f.inner1, f.inner2) == 0) {
                        (&DAT_006adb21)[f.outer * 0xae] = (unsigned char)f.inner1;
                        (&DAT_006adb22)[f.outer * 0xae] = (unsigned char)f.inner2;
                        (&DAT_006adb29)[f.outer * 0xae] = 0x10;
                        (&DAT_006adb28)[f.outer * 0xae] = (&DAT_006adb29)[f.outer * 0xae];
                        f.inner2 = 3;
                        f.inner1 = 0xe;
                    }
                }
            }
        scan_end:;
        }
    }
}
