// MATCH: exact
// Oracle function at virtual address 0x004b2a00.

extern char DAT_0061b340[];
extern char DAT_0061b341[];
extern char DAT_00629da0[];

int FUN_004b2a00(void)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0;
    _f.local_8 = 0;
    _f.local_c = 0;
    _f.local_4 = 0;
    while ((unsigned int)_f.local_4 < 0xc350) {
        if (*(unsigned char *)(DAT_0061b340 + _f.local_8) > 0x7e) {
            for (_f.local_10 = 0; (unsigned int)(*(unsigned char *)(DAT_0061b340 + _f.local_8) - 0x7f & 0xffff) > _f.local_10; _f.local_10++) {
                *(char *)(DAT_00629da0 + _f.local_4) = *(char *)(DAT_0061b341 + _f.local_8);
                _f.local_4++;
            }
            _f.local_8++;
            _f.local_8++;
        }
        else {
            _f.local_c = *(unsigned char *)(DAT_0061b340 + _f.local_8);
            _f.local_8++;
            for (_f.local_10 = 0; (unsigned int)_f.local_c > _f.local_10; _f.local_10++) {
                *(char *)(DAT_00629da0 + _f.local_4) = *(char *)(DAT_0061b340 + _f.local_8);
                _f.local_8++;
                _f.local_4++;
            }
        }
    }
    return _f.local_4;
}
