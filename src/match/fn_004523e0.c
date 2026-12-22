// MATCH: exact
// Oracle function at virtual address 0x004523e0.

#include "engine.h"
#include "driver.h"
#include "team.h"

int contract_is_signed(int team, int role);
unsigned int FUN_0042ae80(int team, int role);
int find_driver(unsigned int team, unsigned int seat);
int FUN_00452350(unsigned int engine);

unsigned int FUN_004523e0(int team, unsigned int engine)
{
    struct {
        int flag;
        int category;
        int loop;
        int temp;
    } frame;

    frame.category = FUN_00452350(engine);
    if (frame.category > 4) {
        return 1;
    }
    if ((engines[engine].contract_type == 2) &&
        (4 < teams[team].last_position)) {
        return 2;
    }
    if ((engines[engine].contract_type == 2) &&
        (engines[engine].price == 0) &&
        (teams[team].last_position < 8)) {
        frame.flag = 0;
        if ((int)teams[team].home_circuit ==
            engines[engine].country) {
            frame.flag = 1;
        }
        else {
            for (frame.loop = 0; frame.loop < 3; frame.loop = frame.loop + 1) {
                frame.temp = find_driver(team, frame.loop) - 1;
                if ((frame.temp >= 0) &&
                    ((int)drivers[frame.temp].country ==
                    engines[engine].country)) {
                    frame.flag = 1;
                }
                if (contract_is_signed(team, frame.loop) != 0) {
                    frame.temp = FUN_0042ae80(team, frame.loop);
                    if ((int)drivers[frame.temp].country ==
                        engines[engine].country) {
                        frame.flag = 1;
                    }
                }
            }
        }
        if (frame.flag == 0) {
            return 3;
        }
    }
    if ((engines[engine].contract_type == 2) &&
        (3 < teams[team].engine_seasons) &&
        (teams[team].engine_seasons != 0xff)) {
        return 4;
    }
    if ((engines[engine].contract_type == 1) &&
        (engines[engine].price == 0)) {
        if (((int)teams[team].home_circuit == engines[engine].country) ||
            ((int)drivers[find_driver(team, 0) - 1].country == engines[engine].country) ||
            ((int)drivers[find_driver(team, 1) - 1].country == engines[engine].country)) {
            goto postguard;
        }
        if (find_driver(team, 2) != 0) {
            if ((int)drivers[find_driver(team, 2) - 1].country == (int)teams[team].home_circuit) {
                goto postguard;
            }
        }
        return 5;
    }
postguard:;
    if ((frame.category >= 2) &&
        (engines[engine].contract_type == 1)) {
        return 6;
    }
    if ((teams[team].engine != engine) &&
        (frame.category >= 1) &&
        (engines[engine].contract_type == 0)) {
        return 7;
    }
    if ((unsigned int)(engines[engine].price * 3) >=
        teams[team].cash) {
        return 8;
    }
    if (teams[team].engine != engine) {
        if (teams[team].previous_engine == engine) {
            return 9;
        }
        if ((engines[engine].contract_type == 2) &&
            (teams[team].older_engine == engine)) {
            return 10;
        }
    }
    if (3 < teams[team].dismissals) {
        return 0xb;
    }
    if (engines[engine].contract_type == 2) {
        return -1;
    }
    if (engines[engine].contract_type == 1) {
        return -2;
    }
    else {
        return -3;
    }
}
