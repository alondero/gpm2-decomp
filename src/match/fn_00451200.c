// MATCH: exact
// Oracle function at virtual address 0x00451200.

extern int DAT_0057b2ee;
extern short DAT_00645d02;
extern int DAT_0066d1a4;
extern unsigned char DAT_006adb1e;
extern short DAT_006dc7e0;
extern int FUN_0040b590();
extern int FUN_00412a50();
extern int FUN_00453970();
extern int FUN_004707e0();
extern int FUN_00475820();
extern int FUN_0047f430();
extern int FUN_004a8b90();
extern int FUN_004a8ce0();
extern int FUN_004c0ca0();
extern int FUN_004d71d0();
extern int FUN_004e78e0();
extern int FUN_004e8470();
extern int FUN_004ef360();
extern int FUN_00518c80();

void FUN_00451200(int param_1)
{
    param_1--;
    switch (param_1) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        FUN_00453970(param_1);
        return;
    case 7:
    case 8:
    case 9:
    case 0xa:
    case 0xb:
    case 0xc:
        FUN_00412a50(param_1 - 7);
        return;
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
        FUN_004e8470(param_1 - 0xd);
        return;
    case 0x13:
    case 0x14:
    case 0x15:
        FUN_00475820(param_1 - 0x13);
        return;
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
        FUN_0047f430(param_1 - 0x16);
        return;
    case 0x1a:
        FUN_004e78e0(0);
        return;
    case 0x1b:
        DAT_0066d1a4 = 0;
        if (FUN_0040b590(DAT_006dc7e0, 3) != 0) {
            FUN_00518c80();
        }
        return;
    case 0x1c:
    case 0x1d:
    case 0x1e:
        DAT_00645d02 = 0;
        FUN_004707e0(param_1 - 0x1c);
        return;
    case 0x1f:
        if (DAT_006adb1e > 0) {
            FUN_004c0ca0();
        }
        if (DAT_0057b2ee != 0) {
            if (FUN_0040b590(DAT_006dc7e0, 1) != 0) {
                FUN_004a8ce0(DAT_006dc7e0);
            }
            return;
        }
        if (FUN_0040b590(-1, 1) != 0) {
            FUN_004a8b90();
        }
        return;
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
        if (DAT_006adb1e > 0) {
            FUN_004c0ca0();
        }
        FUN_004d71d0(param_1 - 0x20);
        return;
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
        DAT_00645d02 = 0;
        FUN_004ef360(param_1 - 0x24);
        return;
    }
}
