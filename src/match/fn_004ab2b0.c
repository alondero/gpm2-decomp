// MATCH: exact
// Oracle function at virtual address 0x004ab2b0.

#include "network_state.h"
#include "result.h"

extern char weather_now;
extern char lap_record_broken;
extern int send_packet();

void send_qualifying_times(void)
{
#pragma pack(push, 1)
    struct {
        int i;
        char pad_1[8];
        short minutes;
        short seconds;
        short fraction;
        char pad_2[14];
        char data;
        char weather_now;
        char kind;
        char lap_record_broken;
        char packet_minutes;
        char packet_seconds;
        short packet_fraction;
        struct {
            char driver;
            char team;
            char car;
            char qualified;
            char minutes;
            char seconds;
            short fraction;
        } times_sent[40];
        int time;
    } _f;
#pragma pack(pop)

    _f.time = 0;
    if (network.mode != 0 && network.player == 0) {
        for (_f.i = 0; qualifying_times.count > _f.i; _f.i++) {
            _f.times_sent[_f.i].driver = qualifying_times.rows[_f.i].driver;
            _f.times_sent[_f.i].team = qualifying_times.rows[_f.i].team;
            _f.times_sent[_f.i].minutes = qualifying_times.rows[_f.i].minutes;
            _f.times_sent[_f.i].seconds = qualifying_times.rows[_f.i].seconds;
            _f.times_sent[_f.i].fraction = qualifying_times.rows[_f.i].fraction;
            _f.times_sent[_f.i].car = qualifying_times.rows[_f.i].car;
            _f.times_sent[_f.i].qualified = qualifying_times.rows[_f.i].qualified;
        }
        _f.time = qualifying_times.rows[0].fraction + (qualifying_times.rows[0].minutes * 0x3c + qualifying_times.rows[0].seconds) * 0x3e8;
        _f.time = _f.time * 0x6b;
        _f.time = _f.time / 0x64;
        _f.minutes = _f.time / 0xea60;
        _f.seconds = _f.time / 0x3e8 - _f.minutes * 0x3c;
        _f.fraction = _f.time % 0x3e8;
        _f.data = (char)qualifying_times.count;
        _f.weather_now = weather_now;
        _f.lap_record_broken = lap_record_broken;
        _f.kind = 1;
        _f.packet_minutes = (char)_f.minutes;
        _f.packet_seconds = (char)_f.seconds;
        _f.packet_fraction = _f.fraction;
        send_packet(0x1a, 0, 0xfe, 0, (int)&_f.data, (qualifying_times.count + 1) * 8);
    }
}
