// MATCH: exact
// Oracle function at virtual address 0x00479850.

extern unsigned char DAT_0069eb33;
extern unsigned char DAT_006ba644;
extern short DAT_006dc7e0;
extern unsigned int DAT_00715078;
extern char s_cars_carovr_d_pcx_007184c0[];
extern char s_cars_suitcl_d_pcx_007184d4[];
extern char s_spondeal_pcx_007184b0[];
int FUN_00409c40(void);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_0047a060(int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_0047b0f0(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int sprintf();

void FUN_00479850(void)
{
    int local_d0;
    char local_cc [200];

    if ((DAT_006ba644 != 0) && (0x61 <= DAT_00715078) && (DAT_00715078 <= 0x7a)) {
        local_d0 = 0;
        FUN_00411d80(s_spondeal_pcx_007184b0, 0x34);
        sprintf(local_cc, s_cars_carovr_d_pcx_007184c0, (unsigned int)(unsigned char)(&DAT_0069eb33)[DAT_006dc7e0 * 0xe78])
            ;
        FUN_00411d80(local_cc, 0x34);
        sprintf(local_cc, s_cars_suitcl_d_pcx_007184d4, (unsigned int)(unsigned char)(&DAT_0069eb33)[DAT_006dc7e0 * 0xe78])
            ;
        FUN_00411d80(local_cc, 0x74);
        for (; local_d0 < 0x16; local_d0 = local_d0 + 1) {
            FUN_0047b0f0(DAT_00715078 - 0x61, (int)DAT_006dc7e0, local_d0, 20000, 2);
            FUN_0047a060(0, 0, local_d0, 0xffffffff, 1);
        }
    }
    else {
        FUN_00409c40(DAT_00715078);
    }
    DAT_00715078 = 0;
}
