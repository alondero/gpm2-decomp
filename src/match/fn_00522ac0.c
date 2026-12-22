// MATCH: exact
// Oracle function at virtual address 0x00522ac0.

#include "car.h"

extern char text_buffer[];
extern int app_instance;
extern char DAT_0071c320[];
extern char DAT_0071c324[];
extern char DAT_0071c328[];
extern int gap_between_cars();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern int sprintf();
extern int strchr();
extern int strcpy();
struct block_12 { char bytes[12]; };

int FUN_00522ac0(int car, int other_car, int text, int param_4)
{
#pragma pack(push, 1)
    struct {
        int text;
        int format;
        char local_20[12];
        int result;
        int lap;
        short local_c;
        char pad_1[2];
        short local_8;
        short local_6;
        short local_4;
        char pad_2[1];
        unsigned char local_1;
    } _f;
#pragma pack(pop)

    _f.result = 0;
    *(struct block_12 *)&_f.local_c = *(struct block_12 *)(gap_between_cars((int)_f.local_20, car, other_car));
    if (_f.local_c == -1) {
        _f.lap = cars[car].lap - cars[other_car].lap;
        if (_f.lap != 0) {
            LoadStringA(app_instance, 0x12e0, (int)text_buffer, 0xff);
            _f.format = (int)text_buffer;
            sprintf(text, _f.format, abs(_f.lap));
        }
        else {
            LoadStringA(app_instance, 0x2672, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            strcpy(text, _f.text);
        }
    }
    else {
        if ((param_4 & 1) != 0) {
            if (_f.local_1 != 0 && other_car != car) {
                strcpy(text, (int)DAT_0071c320);
            }
            else {
                if (_f.local_1 == 0) {
                    strcpy(text, (int)DAT_0071c324);
                }
            }
        }
        else {
            *(char *)(text) = 0;
        }
        sprintf(strchr(text, 0), (int)DAT_0071c328, _f.local_8, _f.local_6, _f.local_4);
        _f.result = 1;
    }
    return _f.result;
}
