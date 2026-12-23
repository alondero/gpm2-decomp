// MATCH: exact
// Oracle function at virtual address 0x004ab2b0.

#include "network_state.h"
#include "result.h"

extern char weather_now;
extern char lap_record_broken;
extern int send_packet();

struct sent_time {
    char driver;
    char team;
    char car;
    char qualified;
    char minutes;
    char seconds;
    short fraction;
};

void send_qualifying_times(void)
{
    int this_time;
    int i;
    struct finisher slowest_6;
    struct {
        char count;
        char weather;
        char kind;
        char lap_record_broken;
        char minutes;
        char seconds;
        short fraction;
        struct sent_time rows[40];
    } the_packet;

    this_time = 0;
    if (network.mode != 0 && network.player == 0) {
        for (i = 0; qualifying_times.count > i; i++) {
            the_packet.rows[i].driver = qualifying_times.rows[i].driver;
            the_packet.rows[i].team = qualifying_times.rows[i].team;
            the_packet.rows[i].minutes = qualifying_times.rows[i].minutes;
            the_packet.rows[i].seconds = qualifying_times.rows[i].seconds;
            the_packet.rows[i].fraction = qualifying_times.rows[i].fraction;
            the_packet.rows[i].car = qualifying_times.rows[i].car;
            the_packet.rows[i].qualified = qualifying_times.rows[i].qualified;
        }
        this_time = qualifying_times.rows[0].fraction + (qualifying_times.rows[0].minutes * 0x3c + qualifying_times.rows[0].seconds) * 0x3e8;
        this_time = this_time * 0x6b;
        this_time = this_time / 0x64;
        slowest_6.minutes = this_time / 0xea60;
        slowest_6.seconds = this_time / 0x3e8 - slowest_6.minutes * 0x3c;
        slowest_6.fraction = this_time % 0x3e8;
        the_packet.count = (char)qualifying_times.count;
        the_packet.weather = weather_now;
        the_packet.lap_record_broken = lap_record_broken;
        the_packet.kind = 1;
        the_packet.minutes = (char)slowest_6.minutes;
        the_packet.seconds = (char)slowest_6.seconds;
        the_packet.fraction = slowest_6.fraction;
        send_packet(0x1a, 0, 0xfe, 0, (int)&the_packet, (qualifying_times.count + 1) * 8);
    }
}
