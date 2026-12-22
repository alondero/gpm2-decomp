// MATCH: exact
// Oracle function at virtual address 0x0046daa0.

#include "chassis.h"
#include "team.h"

extern int network_mode;
extern int fitted_part();
extern int send_packet();

void FUN_0046daa0(int team, int seat)
{
#pragma pack(push, 1)
    struct {
        int component;
        int part;
        char data[44];
        int data_2;
    } _f;
#pragma pack(pop)

    _f.data_2 = (int)_f.data;
    _f.part = (int)(chassis[team][seat].part);
    if (network_mode != 0) {
        *(char *)(_f.data_2) = (char)team;
        _f.data_2++;
        *(char *)(_f.data_2) = (char)seat;
        _f.data_2++;
        for (_f.component = 0; _f.component < 0x13; _f.component++) {
            *(char *)(_f.data_2) = fitted_part(team, seat, _f.component, 0, 2);
            _f.data_2++;
            *(char *)(_f.data_2) = *(char *)(_f.part + _f.component * 2 + 0x2e);
            _f.data_2++;
        }
        *(int *)(_f.data_2) = teams[team].cash;
        send_packet(0x68, 0, 0xfe, 0, (int)_f.data, 0x2c);
    }
}
