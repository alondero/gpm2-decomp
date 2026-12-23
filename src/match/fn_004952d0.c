// MATCH: exact
// Oracle function at virtual address 0x004952d0.

#include "car.h"
#include "driver.h"

extern char weather_now;
extern unsigned char session_type;
extern short minimum_weight;

void work_out_car_score(int car)
{
    char condition;
    int local_8c_p[6][5];
    int local_14_b;
    int local_10_f;
    int compound_9;
    int local_8;
    int wet_weather_3;

    condition = cars[car].tyres[cars[car].tyre_set].condition;
    local_14_b = 0;
    local_8c_p[0][0] = 0x32;
    local_8c_p[0][1] = 0x19;
    local_8c_p[0][2] = 1;
    local_8c_p[0][3] = 5;
    local_8c_p[0][4] = 8;
    local_8c_p[1][0] = 0;
    local_8c_p[1][1] = 0;
    local_8c_p[1][2] = 6;
    local_8c_p[1][3] = 8;
    local_8c_p[1][4] = 0xc;
    local_8c_p[2][0] = 1;
    local_8c_p[2][1] = 1;
    local_8c_p[2][2] = 7;
    local_8c_p[2][3] = 0xa;
    local_8c_p[2][4] = 0xf;
    local_8c_p[3][0] = 2;
    local_8c_p[3][1] = 2;
    local_8c_p[3][2] = 8;
    local_8c_p[3][3] = 0xc;
    local_8c_p[3][4] = 0x12;
    local_8c_p[4][0] = 3;
    local_8c_p[4][1] = 3;
    local_8c_p[4][2] = 9;
    local_8c_p[4][3] = 0xf;
    local_8c_p[4][4] = 0x15;
    local_8c_p[5][0] = 4;
    local_8c_p[5][1] = 4;
    local_8c_p[5][2] = 0xa;
    local_8c_p[5][3] = 0x12;
    local_8c_p[5][4] = 0x19;
    local_10_f = 0;
    if (cars[car].driver == -1) {
    }
    else {
        wet_weather_3 = drivers[cars[car].driver].wet_weather;
        compound_9 = cars[car].tyres[cars[car].tyre_set].compound;
        if (weather_now >= 2) {
            local_10_f += weather_now * 0x7530 + 0xfa0;
            if (weather_now > wet_weather_3) {
                local_14_b -= (weather_now - wet_weather_3) * 0x19;
                if (compound_9 != 6) {
                    local_14_b -= (weather_now - wet_weather_3) * 0xc8;
                }
            }
            local_10_f += local_8c_p[compound_9 - 6][weather_now] * 0x2710;
        }
        else {
            local_10_f += local_8c_p[compound_9 - 6][weather_now] * 0x1f4;
        }
        local_8 = cars[car].weight - minimum_weight;
        local_8 += cars[car].fuel_laps * 2;
        if (cars[car].fuel_laps > 7) {
            local_8 += (cars[car].fuel_laps - 7) * 0x64;
        }
        if (cars[car].laps_since_pit < 5 && session_type == 5) {
            local_10_f += (5 - cars[car].laps_since_pit) * 0x1770;
        }
        local_10_f += local_8 * 0x16;
        local_14_b -= local_10_f / 0x64;
        if (weather_now >= 2) {
        }
        else {
            if (condition < 0xb) {
                local_14_b -= 0x7d0;
            }
            else {
                if (condition < 0x1b) {
                    local_14_b -= 0x3e8;
                }
                else {
                    if (condition < 0x25) {
                        local_14_b -= 0x1f4;
                    }
                    else {
                        if (condition < 0x38) {
                            local_14_b -= 0x12c;
                        }
                        else {
                            if (condition < 0x62) {
                            }
                            else {
                                local_14_b -= 0x1f4;
                            }
                        }
                    }
                }
            }
        }
        cars[car].score = local_14_b;
    }
}
