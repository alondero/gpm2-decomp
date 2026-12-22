// MATCH: exact
// Oracle function at virtual address 0x004b2a00.

extern char DAT_0061b340[];
extern char DAT_0061b341[];
extern char DAT_00629da0[];

int FUN_004b2a00(void)
{
#pragma pack(push, 1)
    struct {
        int i;
        int local_c;
        int count;
        int count_2;
    } _f;
#pragma pack(pop)

    _f.i = 0;
    _f.count = 0;
    _f.local_c = 0;
    _f.count_2 = 0;
    while ((unsigned int)_f.count_2 < 0xc350) {
        if (*(unsigned char *)(DAT_0061b340 + _f.count) > 0x7e) {
            for (_f.i = 0; (unsigned int)(*(unsigned char *)(DAT_0061b340 + _f.count) - 0x7f & 0xffff) > _f.i; _f.i++) {
                *(char *)(DAT_00629da0 + _f.count_2) = *(char *)(DAT_0061b341 + _f.count);
                _f.count_2++;
            }
            _f.count++;
            _f.count++;
        }
        else {
            _f.local_c = *(unsigned char *)(DAT_0061b340 + _f.count);
            _f.count++;
            for (_f.i = 0; (unsigned int)_f.local_c > _f.i; _f.i++) {
                *(char *)(DAT_00629da0 + _f.count_2) = *(char *)(DAT_0061b340 + _f.count);
                _f.count++;
                _f.count_2++;
            }
        }
    }
    return _f.count_2;
}
