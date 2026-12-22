// MATCH: exact
// Oracle function at virtual address 0x004c95b0.

#include "chassis.h"

extern int unused_0;
extern char newest_legal_part[];
extern char part_count[];
extern int fitted_part();
extern int FUN_00460130();
extern int book_payment();
extern int FUN_004c9870();
extern int newest_part();
extern int FUN_004c9d00();
extern int FUN_004d1c00();
extern int memcpy();
extern int rand();

void FUN_004c95b0(void)
{
#pragma pack(push, 1)
    struct {
        int i;
        int team;
        int component;
        int local_1c;
        char local_18[16];
        int part;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_1c = (int)_f.local_18;
    _f.i = 0;
    _f.local_4 = FUN_004c9d00(_f.local_1c);
    for (_f.i = 0; _f.local_4 >= _f.i; _f.i++) {
        _f.team = *(unsigned char *)(_f.local_1c);
        _f.local_1c++;
        for (_f.component = 0; _f.component < 0x13; _f.component++) {
            if (_f.i < 3) {
                _f.part = *(unsigned char *)(part_count + _f.component);
                if (rand() * 0xa / 0x7fff == 1) {
                    _f.part -= rand() * 3 / 0x7fff;
                }
            }
            else {
                if (_f.i < 6) {
                    _f.part = *(unsigned char *)(part_count + _f.component);
                    if (rand() * 2 / 0x7fff == 1) {
                        _f.part -= rand() * 5 / 0x7fff;
                    }
                }
                else {
                    if (_f.i < 0xb) {
                        _f.part = *(unsigned char *)(part_count + _f.component) - rand() * 7 / 0x7fff;
                    }
                    else {
                        _f.part = *(unsigned char *)(part_count + _f.component) - rand() * 6 / 0x7fff;
                    }
                }
            }
            if (*(char *)(newest_legal_part + _f.component) < _f.part) {
                _f.part = *(char *)(newest_legal_part + _f.component);
            }
            else {
                if (_f.part < 0) {
                    _f.part = 0;
                }
            }
            if (newest_part(_f.team, _f.component) < _f.part) {
                _f.part = newest_part(_f.team, _f.component);
            }
            fitted_part(_f.team, 0, _f.component, _f.part, 1);
        }
        FUN_004c9870(_f.team, 0);
        memcpy((int)(chassis[_f.team][1].part), (int)(chassis[_f.team]), 0x90);
        memcpy((int)(chassis[_f.team][2].part), (int)(chassis[_f.team]), 0x90);
        FUN_004d1c00(_f.team, 0);
        FUN_004d1c00(_f.team, 1);
        FUN_004d1c00(_f.team, 2);
        book_payment(_f.team, 0xf, FUN_00460130(_f.team, 0) * 3);
    }
}
