// MATCH: exact
// Oracle function at virtual address 0x0052e2d0.

#include "car.h"

extern int network_player;
extern int network_players;
extern int network_mode;
extern int DAT_00638ba8;
extern unsigned char lap_time_watchers;
extern char DAT_00662c80;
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
        unsigned char *local_8;
    } f;

    f.local_10 = f.local_16f;
    if (((network_mode != 0) && (network_player == 0)) && (session_type == 5)) {
        f.count = 0;
        for (f.local_174 = 0; f.local_174 < 0x1a; f.local_174 = f.local_174 + 1) {
            f.car = car_in_place(f.local_174);
            if (cars[f.car].position == f.local_174) {
                f.local_8 = &DAT_00662c80 +
                    f.car * 0x438 +
                    ((unsigned int)cars[f.car].lap - 1) * 3 * 4;
                *f.local_10 = (unsigned char)f.car;
                f.local_10 = f.local_10 + 1;
                *f.local_10 = *(unsigned char *)(f.car * 0x606 + 0x1a + DAT_00638ba8);
                f.local_10 = f.local_10 + 1;
                *f.local_10 = cars[f.car].lap;
                f.local_10 = f.local_10 + 1;
                if ((*(short *)(f.local_8 + 4) == *(short *)(f.local_8 + 6)) &&
                    ((*(short *)(f.local_8 + 4) == 0 && (1 < cars[f.car].lap))))
                {
                    *f.local_10 = 0x85;
                    f.local_10 = f.local_10 + 1;
                }
                else {
                    *f.local_10 = *(unsigned char *)(f.car * 0x606 + 6 + DAT_00638ba8);
                    f.local_10 = f.local_10 + 1;
                }
                *f.local_10 = f.local_8[2];
                f.local_10 = f.local_10 + 1;
                *f.local_10 = f.local_8[4];
                f.local_10 = f.local_10 + 1;
                *f.local_10 = f.local_8[6];
                f.local_10 = f.local_10 + 1;
                *f.local_10 = f.local_8[8];
                f.local_10 = f.local_10 + 1;
                *f.local_10 = (char)(*(short *)(f.local_8 + 8) >> 8);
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
