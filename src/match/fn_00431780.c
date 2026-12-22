// MATCH: exact
// Oracle function at virtual address 0x00431780.

#include "engine.h"

extern int DAT_006909e8;
extern int DAT_006909ec;
extern int DAT_006909f0;
extern int DAT_006909f4;

void FUN_00431780(void)
{
#pragma pack(push, 1)
    struct {
        int i;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.i = 0;
    _f.local_8 = 0x2710;
    _f.local_10 = 0;
    _f.local_4 = 0x2710;
    _f.local_c = 0;
    for (; _f.i < 0x10; _f.i++) {
        _f.local_10 = engines[_f.i].horsepower > _f.local_10 ? engines[_f.i].horsepower : _f.local_10;
        _f.local_8 = engines[_f.i].horsepower < _f.local_8 ? engines[_f.i].horsepower : _f.local_8;
        _f.local_c = engines[_f.i].weight > _f.local_c ? engines[_f.i].weight : _f.local_c;
        _f.local_4 = engines[_f.i].weight < _f.local_4 ? engines[_f.i].weight : _f.local_4;
    }
    DAT_006909f4 = _f.local_8;
    DAT_006909e8 = _f.local_10 - _f.local_8;
    DAT_006909ec = _f.local_4;
    DAT_006909f0 = _f.local_c - _f.local_4;
}
