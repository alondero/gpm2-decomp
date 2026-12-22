// MATCH: exact
// Oracle function at virtual address 0x00522490.

#include "car.h"

int FUN_00522490(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = -1;
    _f.local_24 = -1;
    _f.local_8 = -1;
    _f.local_14 = -1;
    _f.local_1c = -1;
    _f.local_4 = -1;
    return cars[param_1].field_5a0;
    for (_f.local_20 = 0; _f.local_20 < 3; _f.local_20++) {
        _f.local_18 = 1;
        _f.local_24 = _f.local_10;
        switch (_f.local_20) {
        case 0:
            _f.local_c = (int)cars[param_1].field_594;
            break;
        case 1:
            _f.local_c = (int)cars[param_1].field_57c;
            break;
        case 2:
            _f.local_c = (int)cars[param_1].field_588;
            break;
        }
        if (*(short *)(_f.local_c) != -1) {
            if (*(short *)(_f.local_c + 2) > _f.local_8) {
                _f.local_10 = _f.local_20;
            }
            else {
                if (*(short *)(_f.local_c + 2) == _f.local_8) {
                    if (*(short *)(_f.local_c + 4) > _f.local_14) {
                        _f.local_10 = _f.local_20;
                    }
                    else {
                        if (*(short *)(_f.local_c + 4) == _f.local_14) {
                            if (*(short *)(_f.local_c + 6) > _f.local_1c) {
                                _f.local_10 = _f.local_20;
                            }
                            else {
                                if (*(short *)(_f.local_c + 6) == _f.local_1c && *(short *)(_f.local_c + 8) > _f.local_4) {
                                    _f.local_10 = _f.local_20;
                                }
                            }
                        }
                    }
                }
            }
            if ((_f.local_24 + 0) != _f.local_10) {
                _f.local_8 = *(short *)(_f.local_c + 2);
                _f.local_14 = *(short *)(_f.local_c + 4);
                _f.local_1c = *(short *)(_f.local_c + 6);
                _f.local_4 = *(short *)(_f.local_c + 8);
            }
        }
    }
    return _f.local_10;
}
