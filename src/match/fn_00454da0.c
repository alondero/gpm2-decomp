// MATCH: exact
// Oracle function at virtual address 0x00454da0.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_006b2250;
int FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);

int FUN_00454da0(unsigned int param_1)
{
    struct frame {
        int helper;
        int counter;
        int sum;
        int save99c;
        int save998;
        int save994;
    } f;

    f.counter = 0;
    f.save994 = DAT_0069c994;
    f.save998 = DAT_0069c998;
    f.save99c = DAT_0069c99c;
    f.sum = 0;
    DAT_0069c994 = param_1;
    for (; f.counter <= 7; f.counter = f.counter + 1) {
        for (DAT_0069c998 = 0; DAT_0069c998 < 3; DAT_0069c998 = DAT_0069c998 + 1) {
            f.helper = FUN_00456dc0(DAT_0069c994, DAT_0069c998, f.counter, 0, 2);
            f.sum = f.sum + *(int *)(&DAT_006b2250 + (f.counter * 0x10 + f.helper) * 6);
        }
    }
    DAT_0069c994 = f.save994;
    DAT_0069c998 = f.save998;
    DAT_0069c99c = f.save99c;
    return f.sum;
}
