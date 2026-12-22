// MATCH: exact
// Oracle function at virtual address 0x00443160.

extern unsigned char DAT_0069eb58;
extern unsigned char DAT_0069eb59;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b6604;
extern unsigned char DAT_007168d8;
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);

unsigned int FUN_00443160(int param_1, unsigned int param_2)
{
    struct {
        unsigned int result;
        int sum;
        int loop;
        int second;
        int first;
    } f;

    f.result = 50000;
    f.sum = 0;
    f.first = FUN_004416b0(param_1);
    f.second = FUN_00441710(param_1);
    for (f.loop = 0; f.loop < 5; f.loop = f.loop + 1) {
        f.sum = f.sum +
            ((int)*(short *)(&DAT_006ad16c + f.second * 0x4c + f.loop * 2) +
            (int)*(short *)(&DAT_006ac4fc + f.first * 0x4c + f.loop * 2));
    }
    f.result = f.result + f.sum * 500;
    if ((unsigned int)(unsigned char)(&DAT_0069eb58)[param_1 * 0xe78] != param_2) {
        f.result = f.result +
            (unsigned int)(*(int *)(&DAT_007168d8 +
            (unsigned int)(unsigned char)(&DAT_0069eb59)[param_1 * 0xe78] * 4 +
            *(short *)(&DAT_006b6604 + param_2 * 0x94) * 0x54) * f.sum) / 100;
    }
    else {
        f.result = f.result / 10;
    }
    return f.result;
}
