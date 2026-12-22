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
        int local_174;
        unsigned char count;
        unsigned char local_16f [351];
        unsigned char *local_10;
        int car;
        struct lap_time *local_8;
    } f;

    f.local_10 = f.local_16f;
    if (((network_mode != 0) && (network_player == 0)) && (session_type == 5)) {
        f.count = 0;
        for (f.local_174 = 0; f.local_174 < 0x1a; f.local_174 = f.local_174 + 1) {
            f.car = car_in_place(f.local_174);
            if (cars[f.car].position == f.local_174) {
                f.local_8 = &race_time_at_lap[f.car][cars[f.car].lap - 1];
                *f.local_10 = (unsigned char)f.car;
                f.local_10 = f.local_10 + 1;
                *f.local_10 = cars[f.car].laps_since_pit;
                f.local_10 = f.local_10 + 1;
                *f.local_10 = cars[f.car].lap;
                f.local_10 = f.local_10 + 1;
                if ((f.local_8->minutes == f.local_8->seconds) &&
                    ((f.local_8->minutes == 0 && (1 < cars[f.car].lap))))
                {
                    *f.local_10 = 0x85;
                    f.local_10 = f.local_10 + 1;
                }
                else {
                    *f.local_10 = cars[f.car].state;
                    f.local_10 = f.local_10 + 1;
                }
                *f.local_10 = f.local_8->hours;
                f.local_10 = f.local_10 + 1;
                *f.local_10 = f.local_8->minutes;
                f.local_10 = f.local_10 + 1;
                *f.local_10 = f.local_8->seconds;
                f.local_10 = f.local_10 + 1;
                *f.local_10 = f.local_8->fraction;
                f.local_10 = f.local_10 + 1;
                *f.local_10 = (char)(f.local_8->fraction >> 8);
                f.local_10 = f.local_10 + 1;
                f.count++;
            }
            else {
                goto first_scan_done;
            }
        }
    first_scan_done:
        for (f.local_174 = 1; (network_players + 0) > f.local_174; f.local_174 = f.local_174 + 1) {
            if ((((unsigned int)lap_time_watchers + 0) & (1 << *(&f.local_174))) != 0) {
                send_packet(0x43, 0, f.local_174, 0, &f.count, (int)f.local_10 - (int)&f.count);
            }
        }
    }
}
