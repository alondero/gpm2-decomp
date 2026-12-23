// MATCH: exact
// Oracle function at virtual address 0x004ab2b0.

#include "result.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int network_player;
extern int network_mode;
extern char weather_now;
extern char lap_record_broken;
extern char qualifying_count[];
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
        char drivers_sent[1];
        char teams_sent[1];
        char cars_sent[1];
        char qualified_sent[1];
        char minutes_sent[1];
        char seconds_sent[1];
        short fractions_sent[157];
        int time;
    } _f;
#pragma pack(pop)

    _f.time = 0;
    if (network_mode != 0 && network_player == 0) {
        for (_f.i = 0; *(short *)qualifying_count > _f.i; _f.i++) {
            *(char *)(_f.drivers_sent + _f.i * 8) = qualifying_times[_f.i].driver;
            *(char *)(_f.teams_sent + _f.i * 8) = qualifying_times[_f.i].team;
            *(char *)(_f.minutes_sent + _f.i * 8) = qualifying_times[_f.i].minutes;
            *(char *)(_f.seconds_sent + _f.i * 8) = qualifying_times[_f.i].seconds;
            _f.fractions_sent[_f.i * 4] = qualifying_times[_f.i].fraction;
            *(char *)(_f.cars_sent + _f.i * 8) = qualifying_times[_f.i].car;
            *(char *)(_f.qualified_sent + _f.i * 8) = qualifying_times[_f.i].qualified;
        }
        _f.time = qualifying_times[0].fraction + (qualifying_times[0].minutes * 0x3c + qualifying_times[0].seconds) * 0x3e8;
        _f.time = _f.time * 0x6b;
        _f.time = _f.time / 0x64;
        _f.minutes = _f.time / 0xea60;
        _f.seconds = _f.time / 0x3e8 - _f.minutes * 0x3c;
        _f.fraction = _f.time % 0x3e8;
        _f.data = *(char *)qualifying_count;
        _f.weather_now = weather_now;
        _f.lap_record_broken = lap_record_broken;
        _f.kind = 1;
        _f.packet_minutes = (char)_f.minutes;
        _f.packet_seconds = (char)_f.seconds;
        _f.packet_fraction = _f.fraction;
        send_packet(0x1a, 0, 0xfe, 0, (int)&_f.data, (*(short *)qualifying_count + 1) * 8);
    }
}
