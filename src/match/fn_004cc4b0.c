// MATCH: exact
// Oracle function at virtual address 0x004cc4b0.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069ef16;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
int FUN_0042ae40(int param_1, int param_2);
unsigned int FUN_0042ae80(int param_1, int param_2);
unsigned char * FUN_0042aef0(int param_1, int param_2);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_004cc8c0(int param_1, int param_2);

void FUN_004cc4b0(void)
{
    struct frame {
        int local_28c;
        unsigned int auStack_288 [78];
        int local_150;
        int local_14c;
        int local_148;
        unsigned int auStack_144 [78];
        int local_c;
        int local_8;
    } f;

    f.local_c = 0;
    f.local_148 = 0;
    for (f.local_c = 0; f.local_c < 0x4e; f.local_c = f.local_c + 1) {
        f.auStack_144[f.local_c] = 0;
        --(&DAT_006adb29)[f.local_c * 0xae];
        if ((&DAT_006adb29)[f.local_c * 0xae] == 0) {
            f.auStack_288[f.local_c] = 1;
            (&DAT_006adb21)[f.local_c * 0xae] = 0xe;
        }
        else {
            f.auStack_288[f.local_c] = 0;
        }
    }
    for (f.local_28c = 0; f.local_28c < 0xd; f.local_28c = f.local_28c + 1) {
        if ((&DAT_0069eb3b)[f.local_28c * 0xe78] != 2) {
            for (f.local_148 = 0; f.local_148 < 3; f.local_148 = f.local_148 + 1) {
                if (FUN_0042ae40(f.local_28c, f.local_148) != 0) {
                    --*(short *)(&DAT_0069ef16 + (f.local_148 + 4) * 0x34 + f.local_28c * 0xe78);
                }
            }
        }
    }
    for (f.local_28c = 0; f.local_28c < 0xd; f.local_28c = f.local_28c + 1) {
        if ((&DAT_0069eb3b)[f.local_28c * 0xe78] != 2) {
            for (f.local_148 = 0; f.local_148 < 3; f.local_148 = f.local_148 + 1) {
                f.local_150 = FUN_004417d0(f.local_28c, f.local_148);
                if (f.local_150 != 0) {
                    if ((&DAT_006adb29)[(f.local_150 - 1) * 0xae] != 0) {
                        f.local_150 = 0;
                    }
                    else {
                    }
                }
                else {
                    f.local_150 = 1;
                }

                if ((f.local_150 != 0) && (FUN_0042ae40(f.local_28c, f.local_148) != 0)) {
                    f.local_14c = FUN_0042aef0(f.local_28c, f.local_148);
                    f.local_8 = FUN_0042ae80(f.local_28c, f.local_148);
                    if ((&DAT_006adb21)[f.local_8 * 0xae] == 14) {
                        (&DAT_006adb21)[f.local_8 * 0xae] = (unsigned char)f.local_28c;
                        (&DAT_006adb22)[f.local_8 * 0xae] = (unsigned char)f.local_148;
                        *(unsigned int *)(&DAT_006adb24 + f.local_8 * 0xae) = *(unsigned int *)(f.local_14c + 2);
                        *(unsigned int *)(&DAT_006adb38 + f.local_8 * 0xae) = *(unsigned int *)(f.local_14c + 8);
                        *(unsigned int *)(&DAT_006adb3c + f.local_8 * 0xae) = *(unsigned int *)(f.local_14c + 0xc);
                        (&DAT_006adb28)[f.local_8 * 0xae] = *(unsigned char *)(f.local_14c + 6);
                        (&DAT_006adb29)[f.local_8 * 0xae] = (&DAT_006adb28)[f.local_8 * 0xae];
                        *(unsigned char *)(f.local_14c + 0x30) = 0;
                        goto inner_continue;
                    }
                }
            inner_continue:
                ;
            }
        }
    }
    FUN_004cc8c0(0, 0xc);
}
