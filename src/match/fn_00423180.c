// MATCH: exact
// Oracle function at virtual address 0x00423180.

#include "staff.h"
#include "team.h"

extern int unused_0;
extern int page_choice_2;
extern int DAT_006b74a8;
extern int DAT_006b74b0;
extern int DAT_006b74b8;
extern int DAT_006b74d0;
extern short player_team;
extern char staff_kind;
extern int count_assistants();
extern int find_salary_ranges();

int staff_reply(int team, int role, int person, int salary_2, int races, int race_bonus_2, int championship_bonus_2)
{
#pragma pack(push, 1)
    struct {
        int race_bonus;
        int morale;
        int contract_left;
        int team;
        int local_18;
        int championship_bonus;
        int salary;
        int age;
        int staff_talks;
        int ability;
    } _f;
#pragma pack(pop)

    find_salary_ranges();
    switch (role) {
    case 4:
        _f.staff_talks = (int)(&teams[team].staff_talks[0][person]);
        _f.salary = designers[person].salary;
        _f.contract_left = designers[person].contract_left;
        _f.team = (char)designers[person].team;
        _f.race_bonus = designers[person].race_bonus;
        _f.championship_bonus = designers[person].championship_bonus;
        _f.morale = designers[person].morale;
        _f.ability = (char)designers[person].ability;
        _f.age = designers[person].age;
        break;
    case 5:
        _f.staff_talks = (int)(&teams[team].staff_talks[2][person]);
        _f.salary = engineers[person].salary;
        _f.contract_left = engineers[person].contract_left;
        _f.team = (char)engineers[person].team;
        _f.race_bonus = engineers[person].race_bonus;
        _f.championship_bonus = engineers[person].championship_bonus;
        _f.morale = engineers[person].morale;
        _f.ability = (char)engineers[person].ability;
        _f.age = engineers[person].age;
        break;
    case 6:
        _f.staff_talks = (int)(&teams[team].staff_talks[1][person]);
        _f.salary = mechanics[person].salary;
        _f.contract_left = mechanics[person].contract_left;
        _f.team = (char)mechanics[person].team;
        _f.race_bonus = mechanics[person].race_bonus;
        _f.championship_bonus = mechanics[person].championship_bonus;
        _f.morale = mechanics[person].morale;
        _f.ability = (char)mechanics[person].ability;
        _f.age = mechanics[person].age;
        break;
    case 7:
        _f.staff_talks = (int)(&teams[team].staff_talks[3][person]);
        _f.salary = commercial_managers[person].salary;
        _f.contract_left = commercial_managers[person].contract_left;
        _f.team = (char)commercial_managers[person].team;
        _f.race_bonus = commercial_managers[person].race_bonus;
        _f.championship_bonus = commercial_managers[person].championship_bonus;
        _f.morale = commercial_managers[person].morale;
        _f.ability = (char)commercial_managers[person].ability;
        _f.age = commercial_managers[person].age;
        break;
    }
    if (*(unsigned char *)(_f.staff_talks) >= 3) {
        if ((team + 0) == _f.team && _f.contract_left == 0) {
            return 0x47;
        }
        else {
            return -1;
        }
    }
    if (*(unsigned char *)(_f.staff_talks) >= 2) {
        page_choice_2 = 1;
    }
    else {
        page_choice_2 = 0;
    }
    (*(char *)(_f.staff_talks))++;
    if (races > 5) {
        return 0xe;
    }
    if ((team + 0) == _f.team) {
        if (_f.salary < salary_2) {
            staff_kind = (char)role;
            find_salary_ranges();
            _f.local_18 = DAT_006b74b0 >> 2;
            _f.local_18 = (teams[_f.team].position >> 2) * _f.local_18;
            _f.local_18 = _f.local_18 / 0x20;
            _f.local_18 += DAT_006b74a8;
            if (((&salary_2)[0] + 0) < _f.local_18) {
                return 7;
            }
            _f.local_18 = (teams[_f.team].position - teams[_f.team].last_position) + 1;
            if (_f.local_18 > 0 && (_f.local_18 * 5 + 0x64) * _f.salary / 0x64 > salary_2) {
                return 1;
            }
            return 0;
        }
        return 7;
    }
    if (_f.salary > salary_2) {
        if (salary_2 * 0x64 / 0x5a >= _f.salary) {
            return 7;
        }
        if (salary_2 * 0x64 / 0x4b >= _f.salary) {
            return 8;
        }
        if (_f.morale < 2) {
            return 9;
        }
        return 1;
    }
    if ((team + 0) == _f.team) {
        if (races < 1) {
            return 0xa;
        }
        if (((&race_bonus_2)[0] + 0) < _f.race_bonus || ((&championship_bonus_2)[0] + 0) < _f.championship_bonus) {
            return 5;
        }
    }
    if (races < 1) {
        return 2;
    }
    switch (_f.morale) {
    case 0:
        _f.local_18 = 0x32;
        break;
    case 1:
        _f.local_18 = 0x64;
        break;
    case 2:
        _f.local_18 = 0x66;
        break;
    case 3:
        _f.local_18 = 0x69;
        break;
    case 4:
        _f.local_18 = 0x6e;
        break;
    }
    if (team == 0xd) {
        _f.local_18 = _f.ability * 0x14 + 0x14;
    }
    _f.local_18 += (teams[_f.team].position - teams[team].position) * 0xa;
    _f.local_18 = _f.local_18 > 1 ? _f.local_18 : 1;
    if (_f.salary * _f.local_18 / 0x64 >= salary_2) {
        if (_f.morale >= 2) {
            return 8;
        }
        if (_f.morale > 1 && count_assistants(_f.team, role) >= count_assistants(team, role)) {
            return 6;
        }
    }
    if (teams[team].position - teams[_f.team].position > 5) {
        return 4;
    }
    if (_f.morale > 2) {
        _f.local_18 = 2;
        if (teams[_f.team].position < teams[team].position) {
            _f.local_18 = 3;
        }
        if (((&races)[0] + 0) < _f.local_18) {
            return 3;
        }
    }
    if (teams[_f.team].position < 3) {
        staff_kind = (char)role;
        find_salary_ranges();
        if (role == 7) {
            if (race_bonus_2 > 9) {
            }
            else {
                if ((unsigned int)((unsigned int)(teams[_f.team].sponsor_income * race_bonus_2) / 0x64) < DAT_006b74b8 * 0x4b / 0x64) {
                    return 5;
                }
            }
        }
        else {
            if (DAT_006b74b8 * 0x4b / 0x64 > race_bonus_2 || DAT_006b74d0 * 0x4b / 0x64 > championship_bonus_2) {
                return 5;
            }
        }
    }
    if (staff_kind == 7) {
    }
    else {
        if (((&race_bonus_2)[0] + 0) < _f.race_bonus || ((&championship_bonus_2)[0] + 0) < _f.championship_bonus) {
            return 5;
        }
    }
    if (teams[player_team].dismissals > 5) {
        return 0xc;
    }
    if (_f.age >= 0x41) {
        return 0xd;
    }
    return 0;
}
