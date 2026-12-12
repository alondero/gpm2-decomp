// MATCH: exact
// Oracle function at virtual address 0x0052b6b0. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern signed char DAT_0069f621[];
extern int DAT_0069c998;
extern int DAT_006be744;
extern int DAT_006e8eec;
extern int DAT_006f734c;
void FUN_0044af20();
int FUN_004087b0();
void FUN_00406de0();

void FUN_0052b6b0(void)
{
    struct frame {
        int yy;
        int driver;
        int count;
        int ii;
        int color;
    } f;

    f.count = 0;
    FUN_0044af20(DAT_006e8eec + 0x12,DAT_006be744 + 0x22,DAT_006f734c - 0x24,0xeb,1);
    for (f.ii = 0; f.ii < 0x1a; f.ii++) {
        f.driver = DAT_0069f621[(f.ii >> 1) * 3704 + (f.ii & 1)];
        if (f.driver >= 0) {
            if ((DAT_0069c998 - 2 + 0) == f.count) {
                f.color = 100;
            } else {
                f.color = 11;
            }
            if (f.count >= 0xd) {
                f.yy = (f.count - 0xd) * 16;
            } else {
                f.yy = f.count * 16;
            }
            FUN_00406de0(FUN_004087b0(*(short *)(DAT_00638ba8 + f.driver * 0x606 + 0x22)),
                         (f.count < 0xd ? 0x23 : 0xf0) - 0xa,
                         f.yy + 0x24,
                         0,
                         f.color);
            f.count++;
        }
    }
}
