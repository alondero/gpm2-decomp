// MATCH: exact
// Oracle function at virtual address 0x004f89e0.

extern char DAT_0058ab30[];
extern int DAT_005b01fc;
extern int DAT_005b0204;

int FUN_004f89e0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_005b0204;
    for (_f.local_4 = 0; _f.local_4 < DAT_005b0204; _f.local_4++) {
        if (*(int *)(DAT_0058ab30 + _f.local_4 * 0x14) == param_1) {
            return _f.local_4;
        }
    }
    return -1;
    while (DAT_005b0204 != DAT_005b01fc) {
        _f.local_8 = _f.local_4;
        _f.local_4--;
        if (_f.local_8 == 0) {
            _f.local_4 = 6;
        }
        if (*(int *)(DAT_0058ab30 + _f.local_4 * 0x14) == param_1) {
            return _f.local_4;
        }
        if (_f.local_4 == DAT_005b01fc) {
            return -1;
        }
    }
    return -1;
}
