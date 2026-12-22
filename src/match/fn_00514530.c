// MATCH: exact
// Oracle function at virtual address 0x00514530.

#include "car.h"

extern int network_player;
extern int network_mode;

int laps_to_next_stop(int car)
{
    int the_best;
    int i;
    int score_8;

    if (network_mode != 0 && network_player != 0) {
        the_best = *(short *)&((char *)&cars[0])[car * 0x606 + 0x1e] - cars[car].lap;
    } else {
        the_best = *(short *)&((char *)&cars[0])[car * 0x606 + 0x1c];
    }
    for (i = 0; i < 4; i++) {
        if (cars[car].pit_lap[i] != 0xff) {
            score_8 = cars[car].pit_lap[i] - cars[car].lap;
            if (the_best > score_8 && score_8 > 0) {
                the_best = score_8;
            }
        }
    }
    the_best += 2;
    the_best = (*(signed char *)&cars[car].fuel_capacity < the_best ? *(signed char *)&cars[car].fuel_capacity : the_best) > 0 ? (*(signed char *)&cars[car].fuel_capacity < the_best ? *(signed char *)&cars[car].fuel_capacity : the_best) : 0;
    return the_best;
}
