// MATCH: exact
// Oracle function at virtual address 0x004b2b00.

extern int DAT_0061b268;
extern char DAT_0061b340[];
extern char DAT_0061b341[];
extern char DAT_00629d9f[];
extern char DAT_00629da0[];
extern char DAT_00629da1[];
extern char DAT_00629da2[];

int FUN_004b2b00(void)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int count;
        int count_2;
    } _f;
#pragma pack(pop)

    _f.local_14 = 0;
    _f.count_2 = 0;
    _f.count = 0;
    _f.local_c = 0;
    _f.local_10 = 0;
    _f.count_2 = 0;
    _f.count = 0;
    DAT_0061b268 = 0;
    while ((unsigned int)_f.count_2 < 0xc350) {
        switch (_f.local_14) {
        case 0:
            if (*(unsigned char *)(DAT_0061b341 + _f.count_2) == *(unsigned char *)(DAT_0061b340 + _f.count_2)) {
                _f.local_14 = 1;
                DAT_0061b268 = 2;
                _f.local_c = _f.count;
                _f.local_10 = *(unsigned char *)(DAT_0061b340 + _f.count_2);
                *(char *)(DAT_00629da0 + _f.local_c) = 2;
                *(char *)(DAT_00629da1 + _f.local_c) = (char)_f.local_10;
                _f.count++;
                _f.count++;
                _f.count_2++;
                _f.count_2++;
            }
            else {
                _f.local_14 = 2;
                DAT_0061b268 = 3;
                _f.local_c = _f.count;
                *(char *)(DAT_00629da0 + _f.local_c) = 2;
                *(char *)(DAT_00629da1 + _f.count) = *(char *)(DAT_0061b340 + _f.count_2);
                *(char *)(DAT_00629da2 + _f.count) = *(char *)(DAT_0061b341 + _f.count_2);
                _f.count += 3;
                _f.count_2++;
                _f.count_2++;
            }
            break;
        case 2:
            if (*(unsigned char *)(DAT_00629d9f + _f.count) == *(unsigned char *)(DAT_0061b340 + _f.count_2)) {
                (*(char *)(DAT_00629da0 + _f.local_c))--;
                _f.count_2--;
                _f.count--;
                _f.local_14 = 0;
            }
            else {
                *(char *)(DAT_00629da0 + _f.count) = *(char *)(DAT_0061b340 + _f.count_2);
                _f.count++;
                _f.count_2++;
                (*(char *)(DAT_00629da0 + _f.local_c))++;
                DAT_0061b268++;
                if (DAT_0061b268 == 0x7f) {
                    _f.local_14 = 0;
                }
            }
            break;
        case 1:
            if (*(unsigned char *)(DAT_0061b340 + _f.count_2) == _f.local_10) {
                (*(char *)(DAT_00629da0 + _f.local_c))++;
                _f.count_2++;
                DAT_0061b268++;
                if (DAT_0061b268 == 0x7f) {
                    *(char *)(DAT_00629da0 + _f.local_c) = *(unsigned char *)(DAT_00629da0 + _f.local_c) + 0x7f;
                    _f.local_14 = 0;
                }
            }
            else {
                *(char *)(DAT_00629da0 + _f.local_c) = *(unsigned char *)(DAT_00629da0 + _f.local_c) + 0x7f;
                _f.local_14 = 0;
            }
            break;
        }
    }
    if (_f.local_14 == 1) {
        *(char *)(DAT_00629da0 + _f.local_c) = *(unsigned char *)(DAT_00629da0 + _f.local_c) + 0x7f;
    }
    _f.count++;
    _f.count++;
    return _f.count;
}
