// MATCH: exact
// Oracle function at virtual address 0x004c8a80.

extern char races_in_season[];
extern char season_tracks[];
extern char DAT_0069cf10[];
extern short race_index;
extern unsigned char season_number;
extern int add_event();
extern int memset();
extern int rand();

void FUN_004c8a80(void)
{
#pragma pack(push, 1)
    struct {
        int i;
        int roll;
        int roll_2;
        int j;
        int local_6c;
        char buffer[80];
        int roll_3;
        int local_14;
        int roll_4;
        int roll_5;
        int roll_6;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.roll_5 = -2;
    _f.roll_3 = (rand() << 4) / 0x7fff;
    _f.local_14 = 2;
    _f.local_4 = -2;
    _f.roll = 0;
    _f.roll_2 = -1;
    goto LAB_004c8b94;
    _f.roll_2 = rand() * 0x14 / 0x7fff;
    for (_f.j = 0; *(unsigned char *)races_in_season > _f.j; _f.j++) {
        if (*(short *)(season_tracks + _f.j * 2) == _f.roll_2) {
            _f.j = 0;
            _f.roll_2++;
            if (_f.roll_2 == 0x14) {
                _f.roll_2 = 0;
            }
        }
    }
    *(char *)races_in_season = 0x11;
    _f.roll = rand() * 0x11 / 0x7fff;
    for (_f.j = 0x10; _f.roll < _f.j; _f.j--) {
        *(short *)(season_tracks + _f.j * 2) = *(short *)(races_in_season + _f.j * 2);
    }
    *(short *)(season_tracks + _f.roll * 2) = _f.roll_2;
    goto LAB_004c8c0b;
LAB_004c8b94:
    ;
    if (*(unsigned char *)races_in_season == 0x11) {
        *(char *)races_in_season = 0x10;
        do {
            _f.roll = (rand() << 4) / 0x7fff;
        } while (_f.roll == _f.roll_3);
        _f.roll_2 = *(short *)(season_tracks + _f.roll * 2);
        for (_f.j = _f.roll; _f.j < 0x11; _f.j++) {
            *(short *)(season_tracks + _f.j * 2) = *(short *)(DAT_0069cf10 + _f.j * 2);
        }
    }
LAB_004c8c0b:
    ;
    do {
        _f.roll_6 = rand() * *(unsigned char *)races_in_season / 0x7fff;
    } while (_f.roll_6 == _f.roll_3);
    _f.roll_4 = rand() * 0x14 / 0x7fff;
    for (_f.j = 0; *(unsigned char *)races_in_season > _f.j; _f.j++) {
        if (*(short *)(season_tracks + _f.j * 2) == _f.roll_4 || (_f.roll_2 + 0) == _f.roll_4 || *(short *)(season_tracks + _f.roll_3 * 2) == _f.roll_4 || *(short *)(season_tracks + _f.roll_6 * 2) == _f.roll_4) {
            _f.j = 0;
            _f.roll_4++;
            if (_f.roll_4 == 0x14) {
                _f.roll_4 = 0;
            }
        }
    }
    _f.local_6c = *(short *)(season_tracks + _f.roll_3 * 2);
    *(short *)(season_tracks + _f.roll_3 * 2) = _f.roll_4;
    if (rand() * 0x64 / 0x7fff < 0x1e) {
        _f.roll_5 = rand() * 0x14 / 0x7fff;
        for (_f.j = 0; *(unsigned char *)races_in_season > _f.j; _f.j++) {
            if (*(short *)(season_tracks + _f.j * 2) == _f.roll_5 || _f.roll_2 == _f.roll_5 || (_f.roll_5 + 0) == _f.roll_4 || (_f.local_6c + 0) == _f.roll_5 || *(short *)(season_tracks + _f.roll_3 * 2) == _f.roll_5 || *(short *)(season_tracks + _f.roll_6 * 2) == _f.roll_5) {
                _f.j = 0;
                _f.roll_5++;
                if (_f.roll_5 == 0x14) {
                    _f.roll_5 = 0;
                }
            }
        }
        _f.local_4 = *(short *)(season_tracks + _f.roll_6 * 2);
        *(short *)(season_tracks + _f.roll_6 * 2) = _f.roll_5;
    }
    memset((int)_f.buffer, 0, 0x50);
    for (_f.j = 0; *(unsigned char *)races_in_season > _f.j; _f.j++) {
        (*(int *)(_f.buffer + *(short *)(season_tracks + _f.j * 2) * 4))++;
    }
    for (_f.j = 0; *(unsigned char *)races_in_season > _f.j; _f.j++) {
        if (*(int *)(_f.buffer + *(short *)(season_tracks + _f.j * 2) * 4) > 1) {
            for (_f.i = 0; _f.i < 0x14; _f.i++) {
                if (*(int *)(_f.buffer + _f.i * 4) == 0) {
                    if (*(short *)(season_tracks + _f.j * 2) == _f.roll_4) {
                        _f.roll_4 = *(short *)(season_tracks + _f.j * 2);
                    }
                    else {
                        if (*(short *)(season_tracks + _f.j * 2) == _f.roll_5) {
                            _f.roll_5 = *(short *)(season_tracks + _f.j * 2);
                        }
                    }
                    *(short *)(season_tracks + _f.j * 2) = _f.i;
                    (*(int *)(_f.buffer + _f.i * 4))++;
                    break;
                }
            }
        }
    }
    if (season_number != 9 || (*(unsigned char *)races_in_season + 0) > race_index + 1) {
        add_event(4, 0, 1, 4, _f.roll_4, _f.local_6c, _f.roll_5, _f.local_4, _f.roll_2, -1);
    }
}
