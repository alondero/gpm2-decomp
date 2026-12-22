// MATCH: exact
// Oracle function at virtual address 0x004f89e0.

extern char DAT_0058ab30[];
extern int DAT_005b01fc;
extern int DAT_005b0204;

int FUN_004f89e0(int kind)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int i;
    } _f;
#pragma pack(pop)

    _f.i = DAT_005b0204;
    for (_f.i = 0; _f.i < DAT_005b0204; _f.i++) {
        if (*(int *)(DAT_0058ab30 + _f.i * 0x14) == kind) {
            return _f.i;
        }
    }
    return -1;
    while (DAT_005b0204 != DAT_005b01fc) {
        _f.local_8 = _f.i;
        _f.i--;
        if (_f.local_8 == 0) {
            _f.i = 6;
        }
        if (*(int *)(DAT_0058ab30 + _f.i * 0x14) == kind) {
            return _f.i;
        }
        if (_f.i == DAT_005b01fc) {
            return -1;
        }
    }
    return -1;
}
