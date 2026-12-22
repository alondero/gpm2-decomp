// MATCH: exact
// Oracle function at virtual address 0x004c1130.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"
#include "team.h"

extern int unused_0;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006b3d4c;
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int mechanics_capacity(int mechanic);
unsigned int team_has_test_car(int team);

void work_out_departments(unsigned int team)
{
    int person_index;
    int mm;
    int the_assistant;

    person_index = find_mechanic(team);
    the_assistant = 0;
    mm = mechanics_capacity(person_index);
    teams[team].mechanics.output =
        (teams[team].line_share[2].overall * mm) / 100;
    teams[team].mechanics.available =
        ((100 - teams[team].line_share[2].overall) * mm) / 100;
    teams[team].mechanics.capacity =
        teams[team].mechanics.available;
    person_index = find_designer(team);
    if ((person_index < 0) || (person_index >= 0x20)) {
        person_index = 0;
    }
    for (mm = 0, the_assistant = 0; the_assistant < 5; the_assistant = the_assistant + 1) {
        mm = mm + (int)designers[person_index].assistants[the_assistant] *
            (the_assistant + 1) * 0x14;
    }
    if (teams[team].facility_state[0] == 2) {
        mm = mm * 3;
        mm = mm >> 1;
    }
    teams[team].design.output =
        (teams[team].line_share[0].overall * mm) / 100;
    teams[team].design.available =
        ((100 - teams[team].line_share[0].overall) * mm) / 100;
    teams[team].design.capacity =
        teams[team].design.available;
    person_index = find_engineer(team);
    if ((person_index < 0) || (person_index >= 0x20)) {
        person_index = 0;
    }
    for (mm = 0, the_assistant = 0; the_assistant < 5; the_assistant = the_assistant + 1) {
        mm = mm + (int)engineers[person_index].assistants[the_assistant] *
            (the_assistant + 1) * 0x14;
    }
    if (teams[team].facility_state[1] == 2) {
        mm = mm * 3;
        mm = mm >> 1;
    }
    if (team_has_test_car(team) != 0) {
        mm = mm * 0x6e;
        mm = mm / 100;
    }
    teams[team].engineering.output =
        (teams[team].line_share[1].overall * mm) / 100;
    teams[team].engineering.available =
        ((100 - teams[team].line_share[1].overall) * mm) / 100;
    teams[team].engineering.capacity =
        teams[team].engineering.available;
    teams[team].mechanics_refusals = 0;
    teams[team].designers_refusals = 0;
    teams[team].engineers_refusals = 0;
}
