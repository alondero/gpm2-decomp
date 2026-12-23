// MATCH: exact
// Oracle function at virtual address 0x0052e2d0.

#include "lap.h"
#include "car.h"

extern int network_player;
extern int network_players;
extern int network_mode;
extern unsigned char lap_time_watchers;
extern unsigned char session_type;
int car_in_place(int place);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_lap_times(void)
{
    struct frame {
        int place;
        unsigned char count;
        unsigned char packet [351];
        unsigned char *packet_end;
        int car;
        struct lap_time *lap;
    } f;

    f.packet_end = f.packet;
    if (((network_mode != 0) && (network_player == 0)) && (session_type == 5)) {
        f.count = 0;
        for (f.place = 0; f.place < 0x1a; f.place = f.place + 1) {
            f.car = car_in_place(f.place);
            if (cars[f.car].position == f.place) {
                f.lap = &race_time_at_lap[f.car][cars[f.car].lap - 1];
                *f.packet_end = (unsigned char)f.car;
                f.packet_end = f.packet_end + 1;
                *f.packet_end = cars[f.car].laps_since_pit;
                f.packet_end = f.packet_end + 1;
                *f.packet_end = cars[f.car].lap;
                f.packet_end = f.packet_end + 1;
                if ((f.lap->minutes == f.lap->seconds) &&
                    ((f.lap->minutes == 0 && (1 < cars[f.car].lap))))
                {
                    *f.packet_end = 0x85;
                    f.packet_end = f.packet_end + 1;
                }
                else {
                    *f.packet_end = cars[f.car].state;
                    f.packet_end = f.packet_end + 1;
                }
                *f.packet_end = f.lap->hours;
                f.packet_end = f.packet_end + 1;
                *f.packet_end = f.lap->minutes;
                f.packet_end = f.packet_end + 1;
                *f.packet_end = f.lap->seconds;
                f.packet_end = f.packet_end + 1;
                *f.packet_end = f.lap->fraction;
                f.packet_end = f.packet_end + 1;
                *f.packet_end = (char)(f.lap->fraction >> 8);
                f.packet_end = f.packet_end + 1;
                f.count++;
            }
            else {
                goto first_scan_done;
            }
        }
    first_scan_done:
        for (f.place = 1; (network_players + 0) > f.place; f.place = f.place + 1) {
            if ((((unsigned int)lap_time_watchers + 0) & (1 << *(&f.place))) != 0) {
                send_packet(0x43, 0, f.place, 0, &f.count, (int)f.packet_end - (int)&f.count);
            }
        }
    }
}
