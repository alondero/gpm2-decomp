// MATCH: exact
// Oracle function at virtual address 0x00532960.
// STUCK: only the outer gate conditional differs: the oracle jumps to the
// inner return trampoline while this shape jumps directly to the epilogue.
// Best 97.3%.

#include "network_state.h"

extern short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
void send_car_action();

void send_race_action(int to_one, int car, int action, int value, int value_2)
{
    if (network.mode == 0 || (race_view_on == 0 && session_type != 5)) {
        return;
    }
    if ((race_flags & 8) != 0) {
        return;
    }
    send_car_action(to_one, car, action, value, value_2);
}
