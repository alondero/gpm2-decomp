// MATCH: exact
// Oracle function at virtual address 0x0046f160.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_mode;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47aa;
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);

void FUN_0046f160(int team, int param_2)
{
    struct {
        unsigned char counter;
        unsigned char padding[3];
        unsigned char first;
        unsigned char second;
        unsigned char third;
        unsigned char values[7];
    } f;

    if (network_mode != 0) {
        f.first = (unsigned char)team;
        f.second = (unsigned char)param_2;
        f.third = (&DAT_006b47aa)[((param_2 * 9) << 4) + ((team * 0x1b) << 4)];
        for (f.counter = 0; f.counter < 7; f.counter++) {
            f.values[f.counter] = (&DAT_006b479c)[f.counter * 2 + (param_2 * 0x90) * 1 + team * 0x1b0];
        }
        send_packet(0x6d, 0, 0xfe, 0, &f.first, 10);
    }
}
