// MATCH: exact
// Oracle function at virtual address 0x00443bd0.

extern unsigned int DAT_0069c8fc;
extern unsigned short DAT_0069cf0e;
extern unsigned char DAT_006b65f0;
extern unsigned char DAT_006dd4f8;
extern char s__d___s_00717200[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();

void FUN_00443bd0(int param_1, int param_2)
{
    struct {
        int x;
        int width;
        char text[20];
    } s;

    s.width = 0x1d1;
    s.x = param_1 * 0x10 + 0x75;
    if (param_2 != 0) {
        FUN_00409ad0(s.width, s.x, 0x82, 0x10, 0x700);
    }
    if ((DAT_0069c8fc + 0) == param_1) {
        DAT_006dd4f8 = 0xdc;
    }
    else {
        DAT_006dd4f8 = 0xb;
    }
    sprintf(s.text, s__d___s_00717200, param_1 + 1,
        &DAT_006b65f0 + (short)(&DAT_0069cf0e)[param_1] * 0x94);
    FUN_004039a0(s.text, s.width + 2, s.x, 0);
    if (param_2 != 0) {
        FUN_0044d6a0(s.width, s.x, 0x82, 0x10);
    }
}
