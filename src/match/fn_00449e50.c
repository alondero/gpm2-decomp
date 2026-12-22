// MATCH: exact
// Oracle function at virtual address 0x00449e50.

extern unsigned char DAT_0069c8c4;
extern unsigned char DAT_0069c8cc;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_00717398;
extern unsigned char DAT_007173a8;
extern unsigned char DAT_007173b8;
extern unsigned char DAT_007173c8;
extern unsigned char DAT_007173d8;
extern unsigned char DAT_007173e4;
extern unsigned char DAT_007173f0;
extern unsigned char DAT_00717414;
extern char s_f__gpm2_flis__s_cpal_fli_007173f8[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0043b8a0(void);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int FUN_004ed300(char *param_1, unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int sprintf();
int strcpy();

void FUN_00449e50(void)
{
    struct {
        int flag;
        unsigned char *local_3c[7];
        char local_20[20];
        char local_c[8];
    } f;

    f.local_3c[0] = &DAT_00717398;
    f.local_3c[1] = &(unsigned char)DAT_007173a8;
    f.local_3c[2] = &(unsigned char)DAT_007173b8;
    f.local_3c[3] = &DAT_007173c8;
    f.local_3c[4] = &DAT_007173d8;
    f.local_3c[5] = &DAT_007173e4;
    f.local_3c[6] = &DAT_007173f0;
    f.flag = 0;
    if (DAT_0069c8c4 >= 7) {
        f.local_c[0] = DAT_0069c8c4 + 0x3a;
        f.local_c[1] = 0;
    }
    else {
        strcpy(f.local_c, f.local_3c[DAT_0069c8c4]);
    }
    sprintf(f.local_20, s_f__gpm2_flis__s_cpal_fli_007173f8, f.local_c, DAT_0069c8cc + 0x41);
    FUN_00427b70(0, 0, 100, 0x14, 0xb);
    DAT_006dd4f8 = 10;
    FUN_004039a0(f.local_20, 2, 2, 0);
    FUN_0044d6a0(0, 0, 100, 0x14);
    if (FUN_004ed300(f.local_20, &DAT_00717414, 10, 0x9b, 0x7e, 0, (void *)FUN_00449e50) == 0) {
        if (0x13 < DAT_0069c8c4) {
            FUN_0043b8a0();
        }
        else {
            f.flag = 1;
        }
    }
    if (DAT_0069c8cc < 0xc) {
        DAT_0069c8cc++;
    }
    else {
        DAT_0069c8c4++;
        DAT_0069c8cc = 0;
    }
    if (f.flag != 0) {
        FUN_00449e50();
    }
}
