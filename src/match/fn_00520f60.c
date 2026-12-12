// MATCH: exact
// Oracle function at virtual address 0x00520f60. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_0066d1ac;
extern short DAT_0066d266;
extern unsigned char DAT_0066dc37;
void FUN_0044d6a0();
void FUN_00476150();
void FUN_0049d850();
void FUN_00532960();

void FUN_00520f60(int pp,int mm,int jj)
{
    struct frame {
        int vv;
        int zz;
        int yy;
        int xx;
    } f;

    f.xx = 0x86;
    f.yy = 0x1e;
    f.zz = 0x1ac;
    if (DAT_0066dc37 == 2) {
        if (mm != 0) {
            f.vv = (pp + 0) * f.xx / mm;
        } else {
            f.vv = 0;
        }
        FUN_0049d850(f.yy,f.zz,0x8d,0x1c);
        FUN_00476150(f.yy + 4,f.zz + 5,f.xx,0x15,f.vv,f.xx,4);
        if (jj != 0) {
            FUN_0044d6a0(f.yy,f.zz,0x8d,0x1c);
        }
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 + 0 == 0) {
            FUN_00532960(0,0,0x67,DAT_0066d266,DAT_0066d1ac);
        }
    }
}
