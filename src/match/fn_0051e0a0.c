// MATCH: exact
// Oracle function at virtual address 0x0051e0a0. Workflow: docs/MATCHING.md

extern int DAT_0054dfe0[];
extern int DAT_0054dfe4[];
extern int DAT_0054dfe8[];
extern int DAT_0054dfec[];
extern unsigned char DAT_006adb21[];
void FUN_004de2e0();
void FUN_004e59b0();

void FUN_0051e0a0(int mode)
{
    struct frame {
        int action;
        int yy;
        int ii;
        int xx;
    } f;

    f.ii = 0;
    f.xx = DAT_0054dfe4[f.ii * 4];
    f.yy = DAT_0054dfe8[f.ii * 4];
    f.action = DAT_0054dfec[f.ii * 4];
    for (; f.ii < 0x14; f.ii++) {
        switch (DAT_0054dfe0[f.ii * 4]) {
        case 1:
            if (mode == 1) {
                FUN_004e59b0(0x15,f.xx,f.yy);
                FUN_004de2e0(DAT_006adb21[f.xx * 0xae],0,9,f.xx,f.yy,f.action,-1);
            }
            break;
        case 2:
            if (mode == 1) {
            }
            break;
        }
    }
}
