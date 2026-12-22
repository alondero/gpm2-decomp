// MATCH: exact
// Oracle function at virtual address 0x004877e0.

extern int DAT_00638ba8;
extern char DAT_0069f2a8[];
extern char DAT_006b1ca0[];
extern char DAT_006b1ca8[];
extern char DAT_006b1caa[];
extern char DAT_006b1cac[];
extern short DAT_006b1fac;
extern int FUN_004c3230();

void FUN_004877e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_1f8;
        int local_1f4;
        int local_1f0;
        int local_1ec;
        int local_1e8;
        int local_1e4;
        int local_1e0;
        int local_1dc;
        int local_1d8;
        char local_1d4[4];
        char local_1d0[4];
        char local_1cc[460];
    } _f;
#pragma pack(pop)

    _f.local_1e4 = 0;
    _f.local_1d8 = 0;
    _f.local_1ec = 0x27;
    _f.local_1f8 = 0;
    for (; _f.local_1e4 < 0x27; _f.local_1e4++) {
        *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x502) = 0x27;
    }
    for (_f.local_1e4 = 0; (DAT_006b1fac + 0) > _f.local_1e4; _f.local_1e4++) {
        _f.local_1f0 = *(short *)(DAT_006b1ca0 + _f.local_1e4 * 0x1a);
        *(short *)(_f.local_1f0 * 0x606 + DAT_00638ba8 + 0x4fc) = *(short *)(DAT_006b1ca8 + _f.local_1e4 * 0x1a);
        *(short *)(_f.local_1f0 * 0x606 + DAT_00638ba8 + 0x4fe) = *(short *)(DAT_006b1caa + _f.local_1e4 * 0x1a);
        *(short *)(_f.local_1f0 * 0x606 + DAT_00638ba8 + 0x500) = *(short *)(DAT_006b1cac + _f.local_1e4 * 0x1a);
        *(short *)(_f.local_1f0 * 0x606 + DAT_00638ba8 + 0x502) = _f.local_1e4;
    }
    return;
    for (; _f.local_1e4 < 0x27; _f.local_1e4++) {
        _f.local_1f0 = _f.local_1e4;
        if (FUN_004c3230(0, *(short *)(_f.local_1f0 * 0x606 + DAT_00638ba8 + 0x4f4), *(short *)(_f.local_1f0 * 0x606 + DAT_00638ba8 + 0x4f6), *(short *)(_f.local_1f0 * 0x606 + DAT_00638ba8 + 0x4f8), 0, *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fc), *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fe), *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x500)) != 0) {
            *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fc) = *(short *)(_f.local_1f0 * 0x606 + DAT_00638ba8 + 0x4f4);
            *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fe) = *(short *)(_f.local_1f0 * 0x606 + DAT_00638ba8 + 0x4f6);
            *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x500) = *(short *)(_f.local_1f0 * 0x606 + DAT_00638ba8 + 0x4f8);
            if (*(unsigned char *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x21) == 1 && *(unsigned char *)(DAT_0069f2a8 + *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) >= 5) {
                *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fe) = *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fe) + 5;
                if (*(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fe) >= 0x3c) {
                    *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fe) = 0;
                    (*(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fc))++;
                }
            }
        }
        *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fc) = 0x270f;
        *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x4fe) = 0x270f;
        *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x500) = 0x270f;
        *(short *)(_f.local_1e4 * 0x606 + DAT_00638ba8 + 0x502) = _f.local_1ec - 1;
    }
    for (_f.local_1f4 = 0; _f.local_1f4 < 0x27; _f.local_1f4++) {
        *(int *)(_f.local_1d4 + _f.local_1f4 * 0xc) = *(short *)(_f.local_1f4 * 0x606 + DAT_00638ba8 + 0x4fc);
        *(int *)(_f.local_1d0 + _f.local_1f4 * 0xc) = *(short *)(_f.local_1f4 * 0x606 + DAT_00638ba8 + 0x4fe);
        *(int *)(_f.local_1cc + _f.local_1f4 * 0xc) = *(short *)(_f.local_1f4 * 0x606 + DAT_00638ba8 + 0x500);
    }
    for (_f.local_1e4 = 0; _f.local_1e4 < 0x27; _f.local_1e4++) {
        _f.local_1e8 = 0x2710;
        _f.local_1e0 = _f.local_1e8;
        _f.local_1dc = _f.local_1e0;
        for (_f.local_1f4 = 0; _f.local_1f4 < 0x27; _f.local_1f4++) {
            if (FUN_004c3230(0, *(int *)(_f.local_1d4 + _f.local_1f4 * 0xc), *(int *)(_f.local_1d0 + _f.local_1f4 * 0xc), *(int *)(_f.local_1cc + _f.local_1f4 * 0xc), 0, _f.local_1dc, _f.local_1e0, _f.local_1e8) != 0) {
                _f.local_1f8 = _f.local_1f4;
                _f.local_1dc = *(int *)(_f.local_1d4 + _f.local_1f4 * 0xc);
                _f.local_1e0 = *(int *)(_f.local_1d0 + _f.local_1f4 * 0xc);
                _f.local_1e8 = *(int *)(_f.local_1cc + _f.local_1f4 * 0xc);
            }
        }
        *(short *)(_f.local_1f8 * 0x606 + DAT_00638ba8 + 0x502) = _f.local_1e4;
        *(int *)(_f.local_1d4 + _f.local_1f8 * 0xc) = 0x2710;
        *(int *)(_f.local_1d0 + _f.local_1f8 * 0xc) = 0x2710;
        *(int *)(_f.local_1cc + _f.local_1f8 * 0xc) = 0x2710;
    }
}
