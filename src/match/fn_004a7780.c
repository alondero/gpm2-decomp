// MATCH: exact
// Oracle function at virtual address 0x004a7780.

#include "car.h"

extern int DAT_00638ba8;
extern int DAT_0066e538;
extern int DAT_0066e53c;
extern int track_picture;
int free_track_pictures();
int free_race_cars();
int calloc();

void allocate_race()
{
    free_race_cars();
    free_track_pictures();
    DAT_00638ba8 = calloc(0x27, 0x606);
    DAT_0066e53c = (int)&cars[0];
    track_picture = calloc(1, 0x47b80);
    DAT_0066e538 = track_picture;
}
