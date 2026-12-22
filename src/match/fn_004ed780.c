// MATCH: exact
// Oracle function at virtual address 0x004ed780.

extern int DAT_005b04b0;
extern int DAT_005b08d0;
extern int DAT_005b08d4;
extern int DAT_005b0a84;
extern int FUN_004ee590(int, int, int, short);
extern int FUN_004ee5f0(int, int, char, short);

void FUN_004ed780(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        char local_18;
        char pad_1[3];
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_14 = DAT_005b0a84;
    _f.local_8 = param_1;
    _f.local_10 = DAT_005b08d4;
    _f.local_4 = DAT_005b08d0 + DAT_005b04b0;
    while (--_f.local_14 >= 0) {
        _f.local_c = DAT_005b04b0;
        _f.local_8++;
        _f.local_18 = 0;
        while (((_f.local_c += _f.local_18) + 0) < _f.local_4) {
            _f.local_18 = *(char *)(_f.local_8);
            _f.local_8++;
            if (_f.local_18 >= 0) {
                _f.local_1c = _f.local_8;
                _f.local_8++;
                FUN_004ee5f0(_f.local_c, _f.local_10, *(char *)(_f.local_1c), _f.local_18);
            }
            else {
                _f.local_18 = -_f.local_18;
                FUN_004ee590(_f.local_c, _f.local_10, _f.local_8, _f.local_18);
                _f.local_8 += _f.local_18;
            }
        }
        _f.local_10++;
    }
    return;
}
