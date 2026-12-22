// MATCH: exact
// Oracle function at virtual address 0x00477ea0.

extern int DAT_0069c994;
extern int DAT_006be738;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern char DAT_00717e88;
extern char DAT_00717e8c;
extern char DAT_00717e90;
extern char DAT_00717e94;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
int FUN_00477fe0(void);
int FUN_00478620(void);

void FUN_00477ea0(void)
{
    int local_c;
    int local_8;

    local_8 = 0x69;
    DAT_006dc704 = DAT_006be738;
    DAT_0069c994 = (int)DAT_006dc7e0;
    FUN_0044e0e0(FUN_00477fe0, FUN_00478620, FUN_0040bd00);
    FUN_0044e240(0, &DAT_00717e88, 0x23a, 0x199, 2, 0x400d, 0, 0xb, 0);
    FUN_0044e240(0x3c, &DAT_00717e8c, 0x11b, 0x1ab, 1, 0, 0, 0x57, 0x8000);
    FUN_0044e240(0x3c, &DAT_00717e90, 0x193, 0x1ab, 1, 0, 0, 0x57, 0x8000);
    FUN_0044e240(0x3c, &DAT_00717e94, 0x20b, 0x1ab, 1, 0, 0, 0x57, 0x8000);
    for (local_c = 0; local_c < 9; local_c = local_c + 1) {
        FUN_0044e240(0, (&PTR_s_Active_Suspension_0071e6f8)[local_c], 0x28, local_8, 4, local_c + 0x31, 0, 0, 0)
            ;
        local_8 = local_8 + 0x20;
    }
    FUN_004508b0();
    FUN_0044ead0(0);
}
