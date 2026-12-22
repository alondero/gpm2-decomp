// MATCH: exact
// Oracle function at virtual address 0x00522300.

#include "car.h"
#include "team.h"

extern unsigned char *DAT_00638ba8;
extern unsigned char session_type;
int fuel_tank_laps();
int laps_to_next_stop();

void set_start_fuel(int restored)
{
    int aa;
    int car;

    for (car = 0; car < 0x27; car++) {
        if (teams[cars[car].team].control == 1) {
            aa = 0;
            switch (session_type) {
            case 5:
                if (restored != 0) {
                    aa = 0;
                } else {
                    if (cars[car].fuel_laps <= 5) {
                        aa = fuel_tank_laps(car);
                    }
                }
                aa = laps_to_next_stop(car);
                break;
            case 4:
                if (cars[car].fuel_laps <= 5) {
                    aa = laps_to_next_stop(car);
                }
                break;
            case 1:
            case 3:
                aa = 5;
                break;
            case 2:
                aa = 5;
                break;
            }
            if (aa != 0) {
                DAT_00638ba8[car * 0x606 + 0x7e] = (unsigned char)aa;
            }
        }
    }
}
