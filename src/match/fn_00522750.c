// MATCH: exact
// Oracle function at virtual address 0x00522750.

#include "car.h"

struct block_12 { char bytes[12]; };
extern int time_is_faster();
extern int last_split_passed();
extern int split_time();
extern int memcpy();

int gap_between_cars(int gap, int car, int other_car)
{
    struct {
        int buffer;
        int split_2;
    } packet_2;
    struct {
        short buffer_2;
        short local_16;
        short local_14;
        short local_12;
        short local_10;
        char pad_1[1];
        char local_d;
    } the_packet;
    int local_1;
    int this_split;

    this_split = last_split_passed(car);
    if (other_car == car) {
        packet_2.buffer = split_time(car, this_split);
        memcpy((int)&the_packet.buffer_2, packet_2.buffer, 0xc);
        the_packet.buffer_2 = 0;
        the_packet.local_d = 1;
    }
    else {
        packet_2.split_2 = last_split_passed(other_car);
        if (this_split == -1 || (packet_2.split_2 < this_split && cars[car].lap == cars[other_car].lap) || (packet_2.split_2 > this_split && cars[car].lap - 1 == cars[other_car].lap) || cars[car].lap - 1 > cars[other_car].lap) {
            the_packet.buffer_2 = 0xffff;
        }
        else {
            packet_2.buffer = split_time(car, this_split);
            local_1 = split_time(other_car, this_split);
            if (*(short *)(local_1) == -1 || (*(short *)(local_1) + 0) != *(short *)(packet_2.buffer)) {
                the_packet.buffer_2 = 0xffff;
            }
            else {
                if (time_is_faster(*(short *)(packet_2.buffer + 2), *(short *)(packet_2.buffer + 4), *(short *)(packet_2.buffer + 6), *(short *)(packet_2.buffer + 8), *(short *)(local_1 + 2), *(short *)(local_1 + 4), *(short *)(local_1 + 6), *(short *)(local_1 + 8)) != 0) {
                    the_packet.local_d = 1;
                    the_packet.local_16 = *(short *)(local_1 + 2) - *(short *)(packet_2.buffer + 2);
                    the_packet.local_14 = *(short *)(local_1 + 4) - *(short *)(packet_2.buffer + 4);
                    the_packet.local_12 = *(short *)(local_1 + 6) - *(short *)(packet_2.buffer + 6);
                    the_packet.local_10 = *(short *)(local_1 + 8) - *(short *)(packet_2.buffer + 8);
                }
                else {
                    the_packet.local_d = 0;
                    the_packet.local_16 = *(short *)(packet_2.buffer + 2) - *(short *)(local_1 + 2);
                    the_packet.local_14 = *(short *)(packet_2.buffer + 4) - *(short *)(local_1 + 4);
                    the_packet.local_12 = *(short *)(packet_2.buffer + 6) - *(short *)(local_1 + 6);
                    the_packet.local_10 = *(short *)(packet_2.buffer + 8) - *(short *)(local_1 + 8);
                }
                while (the_packet.local_10 < 0) {
                    the_packet.local_10 = the_packet.local_10 + 0x3e8;
                    if (the_packet.local_12 != 0) {
                        the_packet.local_12--;
                    }
                }
                while (the_packet.local_12 < 0) {
                    the_packet.local_12 = the_packet.local_12 + 0x3c;
                    if (the_packet.local_14 != 0) {
                        the_packet.local_14--;
                    }
                }
                while (the_packet.local_14 < 0) {
                    the_packet.local_14 = the_packet.local_14 + 0x3c;
                    if (the_packet.local_16 != 0) {
                        the_packet.local_16--;
                    }
                }
                the_packet.buffer_2 = 0;
            }
        }
    }
    *(struct block_12 *)(gap) = *(struct block_12 *)&the_packet.buffer_2;
    return gap;
}
