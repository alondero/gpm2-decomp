// MATCH: exact
// Oracle function at virtual address 0x005134f0.

#include "car.h"

extern unsigned char pit_choices_fixed[];
extern int network_player;
extern int network_mode;
extern unsigned char session_type;
extern char session_started;
int next_running_seat_after();

int pit_choice_is_fixed(int player, int slot)
{
    int other_seat;
    int unread;

    unread = player * 3 + slot;
    other_seat = next_running_seat_after(player, slot);
    if (network_mode != 0 && network_player != 0) {
        return pit_choices_fixed[slot];
        goto ret1;
    }
    if (session_started != 0 || session_type != 5) {
        if (session_type < 5) {
            if (other_seat != slot) {
                if (cars[player * 3 + other_seat].state == 0x8d) {
                    goto ret1;
                }
            }
        }
        return 0;
    }
ret1:
    return 1;
}
