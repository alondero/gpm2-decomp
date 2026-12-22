// MATCH: exact
// Oracle function at virtual address 0x004c99d0.

#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern char DAT_006ac4fc[];
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int order_computer_teams();
extern int rand();

void give_computer_assistants(void)
{
#pragma pack(push, 1)
    struct {
        int manager;
        int mechanic;
        int engineer;
        int designer;
        int roll;
        int i;
        int local_50;
        unsigned char team;
        char pad_1[3];
        int teams;
        int local_44;
        int assistant;
        char local_3c;
        char local_3b;
        char local_3a;
        char local_39;
        char local_38;
        char local_37;
        char local_36;
        char local_35;
        char local_34;
        char pad_2[3];
        int roll_2;
        char local_2c[16];
        int local_1c;
        int local_18;
        int roll_3;
        int local_10;
        int local_c;
        int roll_4;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.teams = (int)_f.local_2c;
    _f.local_3c = 3;
    _f.local_3b = 4;
    _f.local_3a = 0xff;
    _f.local_39 = 0xff;
    _f.local_38 = 0xff;
    _f.local_37 = 0xff;
    _f.local_36 = 0xff;
    _f.local_35 = 0xff;
    _f.local_34 = 0xff;
    _f.local_10 = order_computer_teams(_f.teams);
    for (_f.i = 0; _f.i <= _f.local_10; _f.i++) {
        _f.team = *(char *)(_f.teams);
        _f.teams++;
        if (_f.i < 3) {
            _f.local_4 = 0x1e;
            _f.local_18 = 4;
            _f.local_44 = 0x14;
        }
        else {
            if (_f.i < 6) {
                _f.local_4 = 0xa;
                _f.local_18 = 3;
                _f.local_44 = 0x14;
            }
            else {
                if (_f.i < 0xb) {
                    _f.local_4 = 5;
                    _f.local_18 = 1;
                    _f.local_44 = 5;
                }
                else {
                    _f.local_4 = 5;
                    _f.local_18 = 2;
                    _f.local_44 = 2;
                }
            }
        }
        _f.roll_4 = rand() * _f.local_44 / 0x7fff + rand() * 2 / 0x7fff + _f.local_4 - rand() * 2 / 0x7fff;
        _f.roll_2 = rand() * _f.local_44 / 0x7fff + rand() * 2 / 0x7fff + _f.local_4 - rand() * 2 / 0x7fff;
        _f.roll_3 = rand() * _f.local_44 / 0x7fff + rand() * 2 / 0x7fff + _f.local_4 - rand() * 2 / 0x7fff;
        _f.roll = rand() * _f.local_44 / 0x7fff + rand() * 2 / 0x7fff + _f.local_18 - rand() * 2 / 0x7fff;
        for (_f.assistant = 4; _f.assistant >= 0; _f.assistant--) {
            _f.local_1c = _f.roll_4 < 0xa ? _f.roll_4 : 0xa;
            _f.local_4 = _f.roll_2 < 0xa ? _f.roll_2 : 0xa;
            _f.local_c = _f.roll_3 < 0xa ? _f.roll_3 : 0xa;
            _f.local_50 = _f.roll < 0xa ? _f.roll : 0xa;
            _f.designer = find_designer(_f.team);
            designers[_f.designer].assistants[_f.assistant] = _f.local_1c;
            _f.engineer = find_engineer(_f.team);
            *(short *)(DAT_006ac4fc + _f.engineer * 0x4c + _f.assistant * 2) = _f.local_4;
            _f.mechanic = find_mechanic(_f.team);
            mechanics[_f.mechanic].assistants[_f.assistant] = _f.local_c;
            _f.manager = find_commercial_manager(_f.team);
            commercial_managers[_f.manager].assistants[_f.assistant] = _f.local_50;
            _f.roll_4 -= _f.local_1c;
            _f.roll_2 -= _f.local_4;
            _f.roll_3 -= _f.local_c;
            _f.roll -= _f.local_50;
        }
    }
}
