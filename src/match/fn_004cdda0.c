// MATCH: exact
// Oracle function at virtual address 0x004cdda0.

extern char DAT_0069d250[];
extern char DAT_0069d25e[];
extern char DAT_0069d260[];
extern char DAT_0069d262[];
extern char DAT_0069d264[];
extern char DAT_0069d266[];
extern char DAT_0069ec30[];
extern char DAT_0069eccc[];
extern char DAT_0069ed1f[];
extern char DAT_0069f29c[];
extern char DAT_0069f98a[];
extern int FUN_00441770();

void FUN_004cdda0(void)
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

    for (_f.local_14 = 0; _f.local_14 < 0xd; _f.local_14++) {
        _f.local_10 = FUN_00441770(_f.local_14);
        _f.local_4 = *(short *)(DAT_0069d262 + ((&_f.local_10)[0] + 0) * 0x4e) * 3 + *(short *)(DAT_0069d260 + ((&_f.local_10)[0] + 0) * 0x4e) * 2 + *(char *)(DAT_0069d250 + _f.local_10 * 0x4e) * 2 + *(short *)(DAT_0069d264 + _f.local_10 * 0x4e) * 5 + *(short *)(DAT_0069d266 + _f.local_10 * 0x4e) * 0xa + *(short *)(DAT_0069d25e + _f.local_10 * 0x4e);
        _f.local_4 = (0x64 - *(unsigned char *)(DAT_0069ed1f + _f.local_14 * 0xe78)) * _f.local_4;
        _f.local_4 = (unsigned int)_f.local_4 / 0x64;
        for (_f.local_c = 0; _f.local_c < 0x1a; _f.local_c++) {
            if (*(unsigned short *)(DAT_0069eccc + _f.local_14 * 0xe78 + _f.local_c * 2) > 0) {
                _f.local_8 = *(unsigned short *)(DAT_0069eccc + _f.local_14 * 0xe78 + _f.local_c * 2);
                _f.local_8 = (0x5d - *(unsigned char *)(DAT_0069f98a + _f.local_14 * 0xe78)) * _f.local_8;
                _f.local_8 = (unsigned int)_f.local_8 / 0x64;
                *(short *)(DAT_0069eccc + _f.local_14 * 0xe78 + _f.local_c * 2) = _f.local_8;
            }
            *(short *)(DAT_0069eccc + _f.local_14 * 0xe78 + _f.local_c * 2) = (unsigned short)(((unsigned char (*)[6])(DAT_0069ec30 + _f.local_14 * 0xe78))[_f.local_c][0] * _f.local_4) / 0x64 + *(unsigned short *)(DAT_0069eccc + _f.local_14 * 0xe78 + _f.local_c * 2);
        }
        *(int *)(DAT_0069f29c + _f.local_14 * 0xe78) = *(unsigned char *)(DAT_0069ed1f + _f.local_14 * 0xe78);
    }
}
