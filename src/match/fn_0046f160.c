// MATCH: exact
// Oracle function at virtual address 0x0046f160.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47aa;
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);

void FUN_0046f160(int param_1, int param_2)
{
    struct {
        unsigned char counter;
        unsigned char padding[3];
        unsigned char first;
        unsigned char second;
        unsigned char third;
        unsigned char values[7];
    } f;

    if (DAT_0057b2ee != 0) {
        f.first = (unsigned char)param_1;
        f.second = (unsigned char)param_2;
        f.third = (&DAT_006b47aa)[((param_2 * 9) << 4) + ((param_1 * 0x1b) << 4)];
        for (f.counter = 0; f.counter < 7; f.counter++) {
            f.values[f.counter] = (&DAT_006b479c)[f.counter * 2 + (param_2 * 0x90) * 1 + param_1 * 0x1b0];
        }
        FUN_00506c40(0x6d, 0, 0xfe, 0, &f.first, 10);
    }
}
