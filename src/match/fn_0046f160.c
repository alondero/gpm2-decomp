// MATCH: exact
// Oracle function at virtual address 0x0046f160.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern unsigned int network_mode;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47aa;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_gear_ratios(int team, int seat)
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
        f.second = (unsigned char)seat;
        f.third = (&DAT_006b47aa)[((seat * 9) << 4) + ((team * 0x1b) << 4)];
        for (f.counter = 0; f.counter < 7; f.counter++) {
            f.values[f.counter] = (&DAT_006b479c)[f.counter * 2 + (seat * 0x90) + team * 0x1b0];
        }
        send_packet(0x6d, 0, 0xfe, 0, &f.first, 10);
    }
}
