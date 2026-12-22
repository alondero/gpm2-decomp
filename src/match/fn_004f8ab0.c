// MATCH: exact
// Oracle function at virtual address 0x004f8ab0.

extern char DAT_0058ab30[];
extern int DAT_005b0204;
extern int memcpy();

int FUN_004f8ab0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_005b0204;
    for (_f.local_8 = 0; ((&DAT_005b0204)[0] + 0) > _f.local_8; _f.local_8++) {
        if (*(int *)(DAT_0058ab30 + _f.local_8 * 0x14) == param_1) {
            _f.local_4 = _f.local_8;
            break;
        }
    }
    *(int *)(DAT_0058ab30 + _f.local_4 * 0x14) = param_1;
    memcpy((int)(DAT_0058ab30 + _f.local_4 * 0x14 + 4), param_2, 0x10);
    if (((&DAT_005b0204)[0] + 0) == _f.local_4) {
        DAT_005b0204++;
        if (DAT_005b0204 == 7) {
            DAT_005b0204 = 0;
        }
    }
    return _f.local_4;
}
