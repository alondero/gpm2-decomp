// MATCH: exact
// Oracle function at virtual address 0x004793d0.

extern unsigned int DAT_0057b2ee;
int FUN_00479430(int param_1);
int FUN_00502670();
int FUN_00506b90(unsigned int param_1, unsigned int param_2, unsigned int *param_3, int param_4);
int FUN_00509ed0(void);

void FUN_004793d0(void)
{
    struct {
        unsigned char text[16];
        unsigned int val;
        unsigned int pad;
    } frame;

    if (DAT_0057b2ee != 0) {
        FUN_00509ed0();
        frame.val = 0x4d;
        FUN_00506b90(0xfe, 0, frame.text, FUN_00502670);
        goto prompt_done;
    }
    else {
        FUN_00479430(1);
    }
prompt_done:
    ;
}
