// MATCH: exact
// Oracle function at virtual address 0x00489dd0.

extern unsigned int DAT_00638ba8;
extern unsigned short DAT_00645d00;
extern unsigned char DAT_006515fa;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern unsigned short DAT_0067d82c;
int FUN_0048a090(unsigned char param_1);
int FUN_004a1f20(int param_1, int param_2);

void FUN_00489dd0(int param_1, int param_2)
{
    struct {
        int result;
        int unused_c;
        int original;
        int unused_4;
    } f;

    f.unused_4 = 0;
    f.unused_c = 0;
    f.original = (short)DAT_00645d00;
    if (param_2 == 0x10) {
        return;
    }
    DAT_00645d00 = 0xffff;
    f.result = FUN_004a1f20(param_1, param_2);
    DAT_00645d00 = (short)f.original;
    if (f.result == -1) {
        param_1 = 2;
        DAT_00645d00 = 0xffff;
        f.result = FUN_004a1f20(param_1, param_2);
        DAT_00645d00 = (short)f.original;
        if (f.result == -1) {
            return;
        }
    }
    ++DAT_0067d82c;
    if ((*(short *)(f.result * 0x606 + 6 + DAT_00638ba8) == 0x87) || ((DAT_0066e508 & 8) != 0)) {
        FUN_0048a090(f.result);
    }
    if (DAT_0066dc37 == 1) {
        *(unsigned char *)(f.result * 0x606 + 0x5e + DAT_00638ba8) = 0x12;
        *(unsigned char *)(f.result * 0x606 + 0x5f + DAT_00638ba8) = 0xff;
        *(unsigned char *)(f.result * 0x606 + 0x60 + DAT_00638ba8) = 0xff;
        *(unsigned char *)(f.result * 0x606 + 0x61 + DAT_00638ba8) = 0xff;
        *(unsigned short *)(f.result * 0x606 + 0x1e + DAT_00638ba8) = 0x3c;
    }
    else {
        *(unsigned char *)(f.result * 0x606 + 0x5e + DAT_00638ba8) = 3;
        *(unsigned char *)(f.result * 0x606 + 0x5f + DAT_00638ba8) = 6;
        *(unsigned char *)(f.result * 0x606 + 0x60 + DAT_00638ba8) = 9;
        *(unsigned short *)(f.result * 0x606 + 0x1e + DAT_00638ba8) = 0xc;
    }
    *(unsigned short *)(f.result * 0x606 + 0x74 + DAT_00638ba8) =
        (unsigned short)((int)*(short *)(f.result * 0x606 + 0x74 + DAT_00638ba8) & -0x11);
    *(unsigned short *)(f.result * 0x606 + 6 + DAT_00638ba8) = 0x85;
    ++(&DAT_006515fa)[param_2 * 0x62];
}
