// MATCH: exact
// Oracle function at virtual address 0x004c8a80.

extern char races_in_season[];
extern char season_tracks[];
extern char DAT_0069cf10[];
extern short race_index;
extern unsigned char season_number;
extern int FUN_004c3c40();
extern int memset();
extern int rand();

void FUN_004c8a80(void)
{
#pragma pack(push, 1)
    struct {
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        char local_68[80];
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = -2;
    _f.local_18 = (rand() << 4) / 0x7fff;
    _f.local_14 = 2;
    _f.local_4 = -2;
    _f.local_78 = 0;
    _f.local_74 = -1;
    goto LAB_004c8b94;
    _f.local_74 = rand() * 0x14 / 0x7fff;
    for (_f.local_70 = 0; *(unsigned char *)races_in_season > _f.local_70; _f.local_70++) {
        if (*(short *)(season_tracks + _f.local_70 * 2) == _f.local_74) {
            _f.local_70 = 0;
            _f.local_74++;
            if (_f.local_74 == 0x14) {
                _f.local_74 = 0;
            }
        }
    }
    *(char *)races_in_season = 0x11;
    _f.local_78 = rand() * 0x11 / 0x7fff;
    for (_f.local_70 = 0x10; _f.local_78 < _f.local_70; _f.local_70--) {
        *(short *)(season_tracks + _f.local_70 * 2) = *(short *)(races_in_season + _f.local_70 * 2);
    }
    *(short *)(season_tracks + _f.local_78 * 2) = _f.local_74;
    goto LAB_004c8c0b;
LAB_004c8b94:
    ;
    if (*(unsigned char *)races_in_season == 0x11) {
        *(char *)races_in_season = 0x10;
        do {
            _f.local_78 = (rand() << 4) / 0x7fff;
        } while (_f.local_78 == _f.local_18);
        _f.local_74 = *(short *)(season_tracks + _f.local_78 * 2);
        for (_f.local_70 = _f.local_78; _f.local_70 < 0x11; _f.local_70++) {
            *(short *)(season_tracks + _f.local_70 * 2) = *(short *)(DAT_0069cf10 + _f.local_70 * 2);
        }
    }
LAB_004c8c0b:
    ;
    do {
        _f.local_8 = rand() * *(unsigned char *)races_in_season / 0x7fff;
    } while (_f.local_8 == _f.local_18);
    _f.local_10 = rand() * 0x14 / 0x7fff;
    for (_f.local_70 = 0; *(unsigned char *)races_in_season > _f.local_70; _f.local_70++) {
        if (*(short *)(season_tracks + _f.local_70 * 2) == _f.local_10 || (_f.local_74 + 0) == _f.local_10 || *(short *)(season_tracks + _f.local_18 * 2) == _f.local_10 || *(short *)(season_tracks + _f.local_8 * 2) == _f.local_10) {
            _f.local_70 = 0;
            _f.local_10++;
            if (_f.local_10 == 0x14) {
                _f.local_10 = 0;
            }
        }
    }
    _f.local_6c = *(short *)(season_tracks + _f.local_18 * 2);
    *(short *)(season_tracks + _f.local_18 * 2) = _f.local_10;
    if (rand() * 0x64 / 0x7fff < 0x1e) {
        _f.local_c = rand() * 0x14 / 0x7fff;
        for (_f.local_70 = 0; *(unsigned char *)races_in_season > _f.local_70; _f.local_70++) {
            if (*(short *)(season_tracks + _f.local_70 * 2) == _f.local_c || _f.local_74 == _f.local_c || (_f.local_c + 0) == _f.local_10 || (_f.local_6c + 0) == _f.local_c || *(short *)(season_tracks + _f.local_18 * 2) == _f.local_c || *(short *)(season_tracks + _f.local_8 * 2) == _f.local_c) {
                _f.local_70 = 0;
                _f.local_c++;
                if (_f.local_c == 0x14) {
                    _f.local_c = 0;
                }
            }
        }
        _f.local_4 = *(short *)(season_tracks + _f.local_8 * 2);
        *(short *)(season_tracks + _f.local_8 * 2) = _f.local_c;
    }
    memset((int)_f.local_68, 0, 0x50);
    for (_f.local_70 = 0; *(unsigned char *)races_in_season > _f.local_70; _f.local_70++) {
        (*(int *)(_f.local_68 + *(short *)(season_tracks + _f.local_70 * 2) * 4))++;
    }
    for (_f.local_70 = 0; *(unsigned char *)races_in_season > _f.local_70; _f.local_70++) {
        if (*(int *)(_f.local_68 + *(short *)(season_tracks + _f.local_70 * 2) * 4) > 1) {
            for (_f.local_7c = 0; _f.local_7c < 0x14; _f.local_7c++) {
                if (*(int *)(_f.local_68 + _f.local_7c * 4) == 0) {
                    if (*(short *)(season_tracks + _f.local_70 * 2) == _f.local_10) {
                        _f.local_10 = *(short *)(season_tracks + _f.local_70 * 2);
                    }
                    else {
                        if (*(short *)(season_tracks + _f.local_70 * 2) == _f.local_c) {
                            _f.local_c = *(short *)(season_tracks + _f.local_70 * 2);
                        }
                    }
                    *(short *)(season_tracks + _f.local_70 * 2) = _f.local_7c;
                    (*(int *)(_f.local_68 + _f.local_7c * 4))++;
                    break;
                }
            }
        }
    }
    if (season_number != 9 || (*(unsigned char *)races_in_season + 0) > race_index + 1) {
        FUN_004c3c40(4, 0, 1, 4, _f.local_10, _f.local_6c, _f.local_c, _f.local_4, _f.local_74, -1);
    }
}
