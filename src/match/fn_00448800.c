// MATCH: exact
// Oracle function at virtual address 0x00448800.

extern unsigned char DAT_0069c900;
extern char DAT_006dd4f8;
extern char DAT_007153fc;
extern char DAT_0071625a;
extern char s__d____d_00717360[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004488f0(void);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_00448800(int param_1, int param_2)
{
    struct frame {
        int value;
        int xpos;
        char text [20];
        int saved;
    } f;

    f.value = (int)DAT_0071625a;
    f.saved = (int)DAT_006dd4f8;
    f.xpos = 0xfa;
    if (((unsigned char)DAT_007153fc == 1) && (f.value != 0)) {
        if (param_1 != 0) {
            FUN_0049d850(f.xpos, 4, 0x28, 0x14);
        }
        else {
            FUN_004488f0();
        }
        sprintf(f.text, s__d____d_00717360, (unsigned int)DAT_0069c900, f.value);
        DAT_006dd4f8 = 10;
        FUN_004039a0(f.text, f.xpos, 4, 7);
        if (param_2 != 0) {
            FUN_0044d6a0(f.xpos, 4, 0x28, 0x14);
        }
        DAT_006dd4f8 = (char)f.saved;
    }
}
