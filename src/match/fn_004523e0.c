// MATCH: exact
// Oracle function at virtual address 0x004523e0.

#include "engine.h"
#include "driver.h"
#include "team.h"

int FUN_0042ae40(int param_1, int param_2);
unsigned int FUN_0042ae80(int param_1, int param_2);
int find_driver(unsigned int param_1, unsigned int param_2);
int FUN_00452350(unsigned int param_1);

unsigned int FUN_004523e0(int param_1, unsigned int param_2)
{
    struct {
        int flag;
        int category;
        int loop;
        int temp;
    } frame;

    frame.category = FUN_00452350(param_2);
    if (frame.category > 4) {
        return 1;
    }
    if ((engines[param_2].contract_type == 2) &&
        (4 < teams[param_1].last_position)) {
        return 2;
    }
    if ((engines[param_2].contract_type == 2) &&
        (engines[param_2].price == 0) &&
        (teams[param_1].last_position < 8)) {
        frame.flag = 0;
        if ((int)teams[param_1].home_circuit ==
            engines[param_2].country) {
            frame.flag = 1;
        }
        else {
            for (frame.loop = 0; frame.loop < 3; frame.loop = frame.loop + 1) {
                frame.temp = find_driver(param_1, frame.loop) - 1;
                if ((frame.temp >= 0) &&
                    ((int)drivers[frame.temp].country ==
                    engines[param_2].country)) {
                    frame.flag = 1;
                }
                if (FUN_0042ae40(param_1, frame.loop) != 0) {
                    frame.temp = FUN_0042ae80(param_1, frame.loop);
                    if ((int)drivers[frame.temp].country ==
                        engines[param_2].country) {
                        frame.flag = 1;
                    }
                }
            }
        }
        if (frame.flag == 0) {
            return 3;
        }
    }
    if ((engines[param_2].contract_type == 2) &&
        (3 < teams[param_1].engine_seasons) &&
        (teams[param_1].engine_seasons != 0xff)) {
        return 4;
    }
    if ((engines[param_2].contract_type == 1) &&
        (engines[param_2].price == 0)) {
        if (((int)teams[param_1].home_circuit == engines[param_2].country) ||
            ((int)drivers[find_driver(param_1, 0) - 1].country == engines[param_2].country) ||
            ((int)drivers[find_driver(param_1, 1) - 1].country == engines[param_2].country)) {
            goto postguard;
        }
        if (find_driver(param_1, 2) != 0) {
            if ((int)drivers[find_driver(param_1, 2) - 1].country == (int)teams[param_1].home_circuit) {
                goto postguard;
            }
        }
        return 5;
    }
postguard:;
    if ((frame.category >= 2) &&
        (engines[param_2].contract_type == 1)) {
        return 6;
    }
    if ((teams[param_1].engine != param_2) &&
        (frame.category >= 1) &&
        (engines[param_2].contract_type == 0)) {
        return 7;
    }
    if ((unsigned int)(engines[param_2].price * 3) >=
        teams[param_1].cash) {
        return 8;
    }
    if (teams[param_1].engine != param_2) {
        if (teams[param_1].previous_engine == param_2) {
            return 9;
        }
        if ((engines[param_2].contract_type == 2) &&
            (teams[param_1].older_engine == param_2)) {
            return 10;
        }
    }
    if (3 < teams[param_1].dismissals) {
        return 0xb;
    }
    if (engines[param_2].contract_type == 2) {
        return -1;
    }
    if (engines[param_2].contract_type == 1) {
        return -2;
    }
    else {
        return -3;
    }
}
