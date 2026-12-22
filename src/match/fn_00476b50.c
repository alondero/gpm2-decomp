// MATCH: exact
// Oracle function at virtual address 0x00476b50.

extern unsigned char DAT_00692f88;
extern unsigned int DAT_00692fdc;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern unsigned short DAT_006b4754;
extern short DAT_006dc7e0;
extern unsigned int DAT_0071760c;
extern unsigned char DAT_00717e60;
extern unsigned char DAT_00717e64;
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
unsigned int FUN_00464e40(unsigned int param_1);
int FUN_00476ea0(void);
int FUN_004771b0(void);
int FUN_004e06a0(int param_1);

void FUN_00476b50(void)
{
    struct {
        int copy;
        int count;
        int values [17];
    } s;

    s.values[0] = 0;
    s.count = 0;
    s.values[1] = 0x31;
    s.values[2] = 0x32;
    s.values[3] = 0x33;
    s.values[4] = 0x34;
    s.values[5] = 0x35;
    s.values[6] = 0x36;
    s.values[7] = 0x37;
    s.values[8] = 0x38;
    s.values[9] = 0x71;
    s.values[10] = 0x77;
    s.values[0xb] = 0x65;
    s.values[0xc] = 0x72;
    s.values[0xd] = 0x74;
    s.values[0xe] = 0x79;
    s.values[0xf] = 0x75;
    s.values[0x10] = 0x69;
    if (DAT_006dc7e0 == 0) {
        DAT_0069c994 = 1;
    }
    else {
        DAT_0069c994 = 0;
    }
    DAT_0069c994 = 0xffffffff;
    FUN_0044e0e0(FUN_00476ea0, FUN_004771b0, FUN_0040bd00);
    FUN_0044e240(0, &DAT_00717e60, 500, 0x199, 2, 0x71, 0, 9, 0);
    FUN_0044e240(0, &DAT_00717e64, 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    for (; s.values[0] < 0xd; s.values[0] = s.values[0] + 1) {
        if ((((&DAT_006dc7e0)[0] + 0) != s.values[0]) && ((&DAT_0069eb3b)[s.values[0] * 0xe78] != '')) {
            if (FUN_00464e40(s.values[0]) == 0) {
                s.copy = s.count;
                s.count = s.count + 1;
                FUN_0044e800(s.values[0], 0x28, s.copy * 0x10 + 0x6e, 0x14a, 0x10);
                *(int *)(&DAT_00692f88 + (DAT_0071760c - 1) * 0x40) = s.values[s.count];
            }
        }
    }
    DAT_00692fdc = s.count;
    FUN_004508b0();
    FUN_0044ead0(0);
    if ((DAT_006b4754 & 8) != 0) {
        FUN_004e06a0(0x23);
    }
}
