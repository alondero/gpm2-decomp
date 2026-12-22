// MATCH: exact
// Oracle function at virtual address 0x0047de60.

extern char DAT_0069f2a6[];
extern char DAT_007181f0[];
extern char DAT_00718240[];
extern int FUN_0047df70();

int FUN_0047de60(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = *(unsigned char *)(DAT_0069f2a6 + param_1 * 0xe78);
    _f.local_4 = *(unsigned char *)(DAT_00718240 + param_2) * *(int *)(DAT_007181f0 + param_2 * 4) * 0x3e8;
    _f.local_10 = _f.local_4 + FUN_0047df70(param_1);
    if (_f.local_c < 3) {
        _f.local_8 = 5;
    }
    else {
        if (_f.local_c < 6) {
            _f.local_8 = 4;
        }
        else {
            if (_f.local_c < 0xa) {
                _f.local_8 = 2;
            }
            else {
                if (_f.local_c < 0xc) {
                    _f.local_8 = 1;
                }
                else {
                    _f.local_8 = 0;
                }
            }
        }
    }
    if ((unsigned int)(_f.local_8 * 0x186a0) > _f.local_10) {
        _f.local_14 = 0;
    }
    else {
        _f.local_14 = 1;
    }
    return _f.local_14;
}
