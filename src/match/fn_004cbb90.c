// MATCH: exact
// Oracle function at virtual address 0x004cbb90.

#include "team.h"

extern unsigned int network_mode;
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);

void FUN_004cbb90(unsigned char param_1, unsigned char team, unsigned char param_3, int param_4, ...)
{
    struct {
        unsigned char counter;
        int *cursor;
        int value;
        unsigned char first;
        unsigned char second;
        unsigned char third;
        int values[10];
    } frame;

    frame.counter = 0;
    if ((teams[(unsigned int)team].control != 1) || (team == 0)) {
    }
    else {
        frame.first = param_1;
        frame.second = team;
        frame.third = param_3;
        frame.cursor = &param_4;
        do {
            frame.cursor = frame.cursor + 1;
            frame.value = frame.cursor[-1];
            frame.values[frame.counter] = frame.value;
            frame.counter++;
        } while (frame.value != -1 && (unsigned int)frame.counter < 10);
        frame.cursor = 0;
        if (network_mode != 0) {
            send_packet(0x53, 0, team, 0, &frame.first, 0x2c);
        }
    }
}
