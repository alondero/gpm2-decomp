// MATCH: exact
// Oracle function at virtual address 0x004d6b20.

extern int network_players;
extern char DAT_005c94a0[];
extern char DAT_005c94a4[];
extern int saved_screen;

int FUN_004d6b20(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = *(int *)(DAT_005c94a0 + param_1 * 0xc);
    _f.local_14 = *(int *)(DAT_005c94a4 + param_1 * 0xc);
    for (_f.local_4 = 0; ((&network_players)[0] + 0) > _f.local_4; _f.local_4++) {
        if (((&param_1)[0] + 0) != _f.local_4) {
            _f.local_8 = *(int *)(DAT_005c94a0 + _f.local_4 * 0xc);
            _f.local_c = *(int *)(DAT_005c94a4 + _f.local_4 * 0xc);
            if (((_f.local_8 + 0) <= _f.local_10 && _f.local_8 + 0x10 >= _f.local_10 && (_f.local_c + 0) <= _f.local_14 && _f.local_c + 0x10 >= _f.local_14) || (_f.local_10 + 0x10 >= _f.local_8 && _f.local_10 + 0x10 <= _f.local_8 + 0x10 && (_f.local_c + 0) <= _f.local_14 && _f.local_c + 0x10 >= _f.local_14) || (_f.local_10 + 0x10 >= _f.local_8 && _f.local_10 + 0x10 <= _f.local_8 + 0x10 && _f.local_14 + 0x10 >= _f.local_c && (_f.local_c + 0x10 + 0) >= _f.local_14 + 0x10) || ((_f.local_8 + 0) <= _f.local_10 && _f.local_8 + 0x10 >= _f.local_10 && _f.local_14 + 0x10 >= _f.local_c && (_f.local_c + 0x10 + 0) >= _f.local_14 + 0x10)) {
                return _f.local_4 + 1;
            }
        }
    }
    _f.local_8 = _f.local_10;
    _f.local_c = _f.local_14;
    for (_f.local_4 = 0; _f.local_4 < 4; _f.local_4++) {
        _f.local_10 = _f.local_8;
        _f.local_14 = _f.local_c;
        switch (_f.local_4) {
        case 1:
            _f.local_10 += 0x10;
            break;
        case 2:
            _f.local_14 += 0x10;
            break;
        case 3:
            _f.local_10 += 0x10;
            _f.local_14 += 0x10;
            break;
        }
        _f.local_18 = *(unsigned char *)(_f.local_14 * 0x280 + _f.local_10 + saved_screen);
        if (_f.local_18 > 0xc8) {
            return 5;
        }
        else {
            if (_f.local_18 > 0x80) {
                return 6;
            }
        }
    }
    return 0;
}
