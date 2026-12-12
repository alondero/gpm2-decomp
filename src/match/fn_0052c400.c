// MATCH: exact
// Oracle function at virtual address 0x0052c400. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern short DAT_0067d9d0[];
extern char DAT_006dd4f8;
int FUN_004037b0();
int FUN_004039a0();
int FUN_004087b0();
void FUN_0040bd30();
int FUN_00527180();
void FUN_0052c5d0();

void FUN_0052c400(void)
{
    struct frame {
        int driver;
        int ii;
        int yy;
        int xx;
    } f;

    FUN_0040bd30(0x64);
    for (f.ii = 0; f.ii < 2; f.ii++) {
        f.driver = DAT_0067d9d0[f.ii];
        if (f.driver != -1) {
            f.yy = 0x11d;
            if (f.ii == 0) {
                f.xx = 0xfd;
            } else {
                f.xx = 0x1bf;
            }
            DAT_006dd4f8 = 0xdc;
            f.xx = FUN_004037b0(FUN_00527180(f.driver),f.xx,f.yy,0) + 6;
            DAT_006dd4f8 = 0xb;
            FUN_004039a0(FUN_004087b0(*(short *)(DAT_00638ba8 + f.driver * 0x606 + 0x22)),f.xx,f.yy,0);
        }
    }
    FUN_0052c5d0(0xffff,0);
}
