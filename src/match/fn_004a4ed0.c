// MATCH: exact
// Oracle function at virtual address 0x004a4ed0.

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0069f2a1;
extern unsigned char DAT_00718b24;
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004a5000(void);
int FUN_004a5140(void);
int FUN_004a5360(void);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);

void FUN_004a4ed0(void)
{
    unsigned int local_10;
    int local_c;
    int local_8;

    local_8 = 0;
    for (local_c = 0; local_c < 0xd; local_c = local_c + 1) {
        if ((&DAT_0069f2a1)[local_c * 0xe78] != 0) {
            local_8 = local_8 + 1;
        }
    }
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
        local_10 = 0xc;
        if (local_8 == 0) {
            local_10 = 0xb;
        }
        FUN_00506c40(0x1d, 0, 0xfe, 0, &local_10, 4);
    }
    if (local_8 == 0) {
        FUN_004a5360();
    }
    else {
        FUN_0044e0e0(FUN_004a5000, FUN_004a5140, FUN_00407550);
        if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
        }
        else {
            FUN_0044e240(0, &DAT_00718b24, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
        }
        FUN_0044ead0(0);
    }
}
