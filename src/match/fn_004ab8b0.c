// MATCH: exact
// Oracle function at virtual address 0x004ab8b0.

extern int DAT_00638ba8;
extern char DAT_00638d00[];
extern int DAT_0067d820;
extern char DAT_006811a0[];
extern int FUN_004091c0();
extern int FUN_004a1b80();

void FUN_004ab8b0(void)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        int local_18;
        char local_14[2];
        short local_12;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = (int)(DAT_006811a0 + 2);
    for (_f.local_18 = 0; (*(short *)DAT_006811a0 + 0) > _f.local_18; _f.local_18++) {
        _f.local_8 = *(short *)(_f.local_4);
        _f.local_c = *(short *)(_f.local_4 + 2);
        _f.local_10 = *(unsigned char *)(_f.local_c * 0x280 + _f.local_8 + DAT_0067d820);
        switch (_f.local_10) {
        case 0x71:
        case 0x72:
        case 0x73:
            _f.local_1c = _f.local_10;
            break;
        }
        FUN_004091c0(*(short *)(_f.local_4 + 4), _f.local_8 - 4, _f.local_c - 4, 8, 8, (int)DAT_00638d00);
        *(short *)(DAT_00638ba8) = _f.local_8;
        *(short *)(DAT_00638ba8 + 2) = _f.local_c;
        *(short *)(DAT_00638ba8 + 0xa) = *(short *)(_f.local_4 + 4);
        switch (_f.local_1c) {
        case 0x71:
            *(int *)_f.local_14 = FUN_004a1b80(0, 9);
            _f.local_8 = *(short *)_f.local_14;
            _f.local_c = _f.local_12;
            break;
        case 0x72:
            *(int *)_f.local_14 = FUN_004a1b80(0, -9);
            _f.local_8 = *(short *)_f.local_14;
            _f.local_c = _f.local_12;
            break;
        }
        FUN_004091c0(*(short *)(_f.local_4 + 4), _f.local_8 - 4, _f.local_c - 4, 8, 8, (int)DAT_00638d00);
        _f.local_4 += 0xe;
    }
}
