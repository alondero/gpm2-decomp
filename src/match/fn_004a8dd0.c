// MATCH: exact
// Oracle function at virtual address 0x004a8dd0.

extern char DAT_0069ced4;
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern unsigned char DAT_006b4794;
extern unsigned char DAT_00715f80;
int FUN_00459eb0(int param_1, int param_2);
unsigned char * FUN_0045b630(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
unsigned char * FUN_004c9950(int param_1, int param_2);

int FUN_004a8dd0(int param_1, int param_2, unsigned int *param_3)
{
    struct frame {
        int counter;
        int valid;
        int lap;
        unsigned int bits;
    } f;

    f.bits = (unsigned int)*(unsigned short *)(&DAT_006b4794 + (param_2 * 0x90 + sizeof(char) - 1) + param_1 * 0x1b0) & DAT_0069cefc;
    if (f.bits != 0) {
        f.valid = 0;
    }
    else {
        f.valid = 1;
    }
    for (f.counter = 0; f.counter < 0x13; f.counter = f.counter + 1) {
        FUN_0045b630(param_1, param_2, f.counter, 0, &f.lap);
        if ((unsigned char)(&DAT_00715f80)[f.counter] - 1 == f.lap) {
            f.lap = FUN_004c9950(param_1, f.counter);
        }
        if (*(char *)((int)&DAT_0069ced4 + f.counter) < f.lap) {
            f.valid = 0;
            f.bits = f.bits | 1 << (f.counter + 9);
        }
    }
    if (FUN_00459eb0(param_1, param_2) < DAT_0069cefa) {
        f.bits = f.bits | 0x10000000;
        f.valid = 0;
    }
    *param_3 = f.bits;
    return f.valid;
}
