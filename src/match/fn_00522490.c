// MATCH: exact
// Oracle function at virtual address 0x00522490.

#include "car.h"

int FUN_00522490(int car)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int i;
        int local_1c;
        int local_18;
        int local_14;
        int result;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.result = -1;
    _f.local_24 = -1;
    _f.local_8 = -1;
    _f.local_14 = -1;
    _f.local_1c = -1;
    _f.local_4 = -1;
    return cars[car].field_5a0;
    for (_f.i = 0; _f.i < 3; _f.i++) {
        _f.local_18 = 1;
        _f.local_24 = _f.result;
        switch (_f.i) {
        case 0:
            _f.local_c = (int)cars[car].field_594;
            break;
        case 1:
            _f.local_c = (int)cars[car].field_57c;
            break;
        case 2:
            _f.local_c = (int)cars[car].field_588;
            break;
        }
        if (*(short *)(_f.local_c) != -1) {
            if (*(short *)(_f.local_c + 2) > _f.local_8) {
                _f.result = _f.i;
            }
            else {
                if (*(short *)(_f.local_c + 2) == _f.local_8) {
                    if (*(short *)(_f.local_c + 4) > _f.local_14) {
                        _f.result = _f.i;
                    }
                    else {
                        if (*(short *)(_f.local_c + 4) == _f.local_14) {
                            if (*(short *)(_f.local_c + 6) > _f.local_1c) {
                                _f.result = _f.i;
                            }
                            else {
                                if (*(short *)(_f.local_c + 6) == _f.local_1c && *(short *)(_f.local_c + 8) > _f.local_4) {
                                    _f.result = _f.i;
                                }
                            }
                        }
                    }
                }
            }
            if ((_f.local_24 + 0) != _f.result) {
                _f.local_8 = *(short *)(_f.local_c + 2);
                _f.local_14 = *(short *)(_f.local_c + 4);
                _f.local_1c = *(short *)(_f.local_c + 6);
                _f.local_4 = *(short *)(_f.local_c + 8);
            }
        }
    }
    return _f.result;
}
