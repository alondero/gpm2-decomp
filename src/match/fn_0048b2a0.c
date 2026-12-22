// MATCH: exact
// Oracle function at virtual address 0x0048b2a0.

extern char DAT_0054e7fa;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_0057b3cc;
extern unsigned char DAT_0066d254;
extern unsigned int DAT_0066e53c;
extern unsigned char DAT_00718760;
extern unsigned char DAT_0071b344;
int FUN_0048b350(void);
int FUN_00509060(unsigned char param_1, int param_2);

void FUN_0048b2a0(void)
{
    unsigned char local_4;

    local_4 = DAT_0071b344;
    if (DAT_00718760 != 0) {
    }
    else {
        if ((DAT_0057b2ee == 99) || (DAT_0057b2ee == 1)) {
            DAT_0066d254++;
            if ((7 < DAT_0066d254) && (DAT_0054e7fa != 0)) {
                DAT_0066d254 = 0;
                DAT_0057b3cc = 0;
                FUN_00509060(1, 0);
            }
        }
        DAT_00718760 = 1;
        if (DAT_0066e53c != 0) {
            FUN_0048b350();
        }
        DAT_00718760 = 0;
    }
}
