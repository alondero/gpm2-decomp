// MATCH: exact
// Oracle function at virtual address 0x0047c680.

extern unsigned int DAT_0069c99c;
extern unsigned int DAT_00718150;
extern unsigned int DAT_007181a0;
extern unsigned char DAT_00718690;
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e9c0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
int FUN_0047c780(void);
int FUN_0047c9d0(void);
int FUN_0047cfa0(void);
int FUN_004e06a0(int param_1);

void FUN_0047c680(void)
{
    int local_8;

    local_8 = 0;
    DAT_0069c99c = 0xffffffff;
    FUN_0044e0e0(FUN_0047c9d0, FUN_0047cfa0, FUN_0040bd00);
    FUN_0044e240(0, &DAT_00718690, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (; local_8 < 0x14; local_8 = local_8 + 1) {
        FUN_0044e9c0(local_8, (&DAT_00718150)[local_8] - 8, (&DAT_007181a0)[local_8] - 8, 0x30, 0x30);
    }
    FUN_0047c780();
    for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
        FUN_0044e9c0(local_8, 0x14, local_8 * 0x10 + 0x50, 0xf5, 0x10);
    }
    FUN_004508b0();
    FUN_0044ead0(0);
    FUN_004e06a0(0x1c);
}
