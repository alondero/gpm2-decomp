// MATCH: exact
// Oracle function at virtual address 0x004a7e80.

extern unsigned char DAT_0069eb33;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006b47fa;
extern char s_cars_carovr_d_pcx_00718ba8[];
extern char s_cars_scars_d_pcx_00718bbc[];
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_00479d40(unsigned int param_1, unsigned int param_2, int param_3);
int sprintf();

void FUN_004a7e80(int param_1, int param_2, int param_3, unsigned int param_4)
{
    char local_38 [52];

    if (param_4 != 0) {
        param_4 = 0x7fff;
    }
    sprintf(local_38, s_cars_carovr_d_pcx_00718ba8, (unsigned int)(unsigned char)(&DAT_0069eb33)[param_1 * 0xe78]);
    if (param_3 == 0) {
        FUN_00411d80(local_38, 0x34);
    }
    else if (param_3 == 1) {
        FUN_00411d80(local_38, 0x35);
    }
    else if (param_3 == 2) {
        FUN_00411d80(local_38, 0x74);
    }
    if (((param_4 & 2) != 0) &&
        (*(short *)(&DAT_006b47fa + param_2 * 0x90 + param_1 * 0x1b0) < (short)(unsigned short)DAT_006adb1e)) {
        sprintf(local_38, s_cars_scars_d_pcx_00718bbc, (unsigned int)(unsigned char)(&DAT_0069eb33)[param_1 * 0xe78]);
        if (param_3 == 0) {
            FUN_00411d80(local_38, 0x34);
        }
        else if (param_3 == 1) {
            FUN_00411d80(local_38, 0x35);
        }
        else if (param_3 == 2) {
            FUN_00411d80(local_38, 0x74);
        }
    }
    if ((param_4 & 1) != 0) {
        FUN_00479d40(param_1, param_3, 0);
    }
}
