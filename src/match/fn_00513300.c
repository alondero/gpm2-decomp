// MATCH: exact
// Oracle function at virtual address 0x00513300.

#include "car.h"

extern unsigned int network_mode;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char session_started;
extern unsigned int sending_all_pit_stops;
extern unsigned int pit_stops_expected;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int pit_choice_is_fixed(int player, int slot);
int show_pit_stops(int team, unsigned int seat, int param_3);
int send_team_cars(int team);

void send_pit_stops(int target, unsigned int seat, unsigned int stops)
{
    struct {
        unsigned int data_o;
        int session_started;
        unsigned int session_type;
        unsigned int is_fixed;
        unsigned int is_fixed_2;
        unsigned int is_fixed_3;
        unsigned int the_seat;
        unsigned int pit_stops;
        unsigned int race_flags;
        int sending_all_pit_stops;
        int state;
        int state_2;
        int state_3;
        unsigned int lap;
        unsigned int lap_2;
        unsigned int lap_3;
    } the_packet;

    the_packet.data_o = 2;
    the_packet.session_started = (int)session_started;
    the_packet.session_type = (unsigned int)session_type;
    the_packet.is_fixed = 0;
    the_packet.is_fixed_2 = 0;
    the_packet.is_fixed_3 = 0;
    the_packet.the_seat = seat;
    the_packet.pit_stops = stops;
    the_packet.race_flags = (unsigned int)race_flags;
    the_packet.sending_all_pit_stops = sending_all_pit_stops;
    the_packet.state = 0;
    the_packet.state_2 = 0;
    the_packet.state_3 = 0;
    the_packet.lap = 0;
    the_packet.lap_2 = 0;
    the_packet.lap_3 = 0;
    if (network_mode != 0) {
        send_team_cars(target);
        the_packet.is_fixed = pit_choice_is_fixed(target, 0);
        the_packet.is_fixed_2 = pit_choice_is_fixed(target, 1);
        the_packet.is_fixed_3 = pit_choice_is_fixed(target, 2);
        the_packet.state = (int)cars[target * 3].state;
        the_packet.state_2 = (int)cars[target * 3 + 1].state;
        the_packet.state_3 = (int)cars[target * 3 + 2].state;
        the_packet.lap = (unsigned int)cars[target * 3].lap;
        the_packet.lap_2 = (unsigned int)cars[target * 3 + 1].lap;
        the_packet.lap_3 = (unsigned int)cars[target * 3 + 2].lap;
        if ((sending_all_pit_stops == 0) && (pit_stops_expected != 0)) {
        }
        else {
            send_packet(0x1d, 0, target, 0, &the_packet.data_o, 0x40);
        }
        goto done;
        show_pit_stops(target, seat, 1);
    }
done:
    ;
}
