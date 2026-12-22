// MATCH: exact
// Oracle function at virtual address 0x0052fd50.

extern char DAT_0069eb3b[];
extern char DAT_0069ec08[];
extern char DAT_006adb21[];
extern char DAT_006adb34[];
extern short DAT_006dc7e0;
extern int rand();

int FUN_0052fd50(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        char local_18[2];
        short local_16;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0;
    _f.local_4 = 0;
    _f.local_c = 0;
    if (param_2 != 0) {
        _f.local_10 = rand() * 0x3e8 / 0x7fff + 0xfa0;
    }
    if (param_3 != 0) {
        _f.local_4 = rand() * 0x3e8 / 0x7fff + 0x7d0;
        _f.local_4 += param_3 * 0x190;
    }
    _f.local_14 = _f.local_4 > _f.local_10 ? _f.local_4 : _f.local_10;
    if (*(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + param_1 * 0xae) * 0xe78) == 1 && *(unsigned char *)(DAT_0069ec08 + DAT_006dc7e0 * 0xe78) != 0 && _f.local_14 > 0x258) {
        _f.local_14 -= 0x1f4;
    }
    _f.local_8 = *(char *)(DAT_006adb34 + param_1 * 0xae) + 0x3f;
    if (rand() * _f.local_8 / 0x7fff == 0) {
        _f.local_c = rand() * 3 / 0x7fff + 1;
        switch (_f.local_c) {
        case 1:
            if (param_2 != 0) {
                _f.local_14 += rand() * 0xbb8 / 0x7fff + 0xbb8;
            }
            else {
                _f.local_c = 0;
            }
            break;
        case 2:
            if (param_3 != 0) {
                _f.local_14 += rand() * 0x2328 / 0x7fff + 0xbb8;
            }
            else {
                _f.local_c = 0;
            }
            break;
        default:
            _f.local_14 += rand() * 0x7d0 / 0x7fff + 0x7d0;
            break;
        }
    }
    if (_f.local_14 < 0x7d0) {
        _f.local_14 += rand() * 0x1f4 / 0x7fff + 0x7d0;
    }
    *(short *)_f.local_18 = _f.local_14;
    _f.local_16 = _f.local_c;
    return *(int *)_f.local_18;
}
