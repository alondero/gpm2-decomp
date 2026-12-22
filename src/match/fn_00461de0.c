// MATCH: exact
// Oracle function at virtual address 0x00461de0.

extern char DAT_0069eeb4;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char s__d____00717a90[];
extern char s__d____00717a98[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_00461de0(int param_1)
{
    struct {
        int percent;
        char text[12];
    } f;

    f.percent = 100 - (int)*(short *)(&DAT_0069eeb4 + DAT_006dc7e0 * 0xe78);
    FUN_0049d850(0xb4, 0x55, 0x28, 0x10);
    DAT_006dd4f8 = 0xb;
    sprintf(f.text, s__d____00717a90, f.percent);
    FUN_004039a0(f.text, 0xb4, 0x55, 6);
    FUN_0049d850(0x119, 0x65, 0x28, 0x14);
    sprintf(f.text, s__d____00717a98, 100 - f.percent);
    FUN_004039a0(f.text, 0x119, 0x65, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0xb4, 0x50, 0x28, 0x10);
        FUN_0044d6a0(0x119, 0x5f, 0x28, 0x14);
    }
}
