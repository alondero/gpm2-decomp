// MATCH: exact
// Oracle function at virtual address 0x00531890.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"

extern unsigned int network_mode;
extern unsigned int DAT_00638ba8;
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_00508fc0(unsigned int param_1, void *param_2, size_t param_3, int param_4);
int car_is_running(int param_1);

void FUN_00531890(int param_1, unsigned int param_2)
{
    struct {
        unsigned int loop;
        char count;
        char type;
        unsigned char payload[154];
        unsigned char *out;
    } frame;

    frame.out = frame.payload;
    frame.count = 0;
    if (param_1 == 2) {
        frame.type = 1;
    }
    else {
        frame.type = (unsigned char)param_1;
    }
    for (frame.loop = 0; (int)frame.loop < 0x27; frame.loop = frame.loop + 1) {
        if ((((car_is_running(frame.loop) != 0) &&
            (cars[frame.loop].field_018 == 0)) ||
            (frame.loop == 0)) || (frame.loop == 0x10)) {
            *frame.out = *(unsigned char *)(frame.loop * 0x606 + 10 + DAT_00638ba8) | (unsigned char)((frame.loop & 0xf) << 4);
            frame.out = frame.out + 1;
            *frame.out = (unsigned char)((int)cars[frame.loop].x / 3);
            frame.out = frame.out + 1;
            *frame.out = (unsigned char)((int)cars[frame.loop].y / 2);
            frame.out = frame.out + 1;
            if ((car_is_running(frame.loop) != 0) &&
                (cars[frame.loop].field_018 == 0)) {
                *frame.out = *(unsigned char *)(frame.loop * 0x606 + 6 + DAT_00638ba8);
                frame.out = frame.out + 1;
            }
            else {
                *frame.out = 0x8d;
                frame.out = frame.out + 1;
            }
            frame.count++;
        }
    }
    if ((network_mode == 99) || (network_mode == 1)) {
        FUN_00508fc0(0x4c, &frame.count, (int)frame.out - (int)&frame.count, 1);
    }
    else if (param_1 == 2) {
        send_packet(0x8a, 0, param_2, 0, &frame.count, (int)frame.out - (int)&frame.count);
    }
    else {
        send_packet(0x4c, 0, param_2, 0, &frame.count, (int)frame.out - (int)&frame.count);
    }
}
