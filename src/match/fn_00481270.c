// MATCH: exact
// Oracle function at virtual address 0x00481270.

extern int network_player;
extern int network_mode;
extern char DAT_00647490[];
extern char DAT_00651110[];
extern short DAT_00662c78;
extern short track_points;
extern short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char track_path[];
extern char DAT_00678a02[];
extern int DAT_0067d820;
extern char DAT_006811aa[];
extern char DAT_006daf00[];
extern char DAT_00715080;
extern int FUN_00409430();
extern int load_backdrop();
extern int restore_screen();
extern int FUN_00481230();
extern int FUN_004815c0();
extern int draw_race_buttons();
extern int update_race_panel();
extern int FUN_00494590();
extern int FUN_004a1840();
extern int FUN_00531890();
extern int memset();

void FUN_00481270(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        unsigned char local_c;
        char local_b;
        char local_a;
        char local_9;
        char local_8;
        char pad_1[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_28 = 0;
    _f.local_18 = 0;
    _f.local_c = 0xb4;
    _f.local_b = 0xb8;
    _f.local_a = 0xbb;
    _f.local_9 = 0xbf;
    _f.local_8 = 0xc2;
    if (DAT_00715080 != 0x12) {
        FUN_004815c0(param_1);
        _f.local_4 = 0;
        _f.local_14 = _f.local_4;
        _f.local_10 = _f.local_14;
        _f.local_1c = _f.local_c;
        memset((int)DAT_00651110, _f.local_1c, 0x12c);
        memset((int)DAT_00647490, 0, 0x9c40);
        for (_f.local_28 = 2; track_points > _f.local_28; _f.local_28 += 2) {
            _f.local_20 = *(unsigned char *)(*(short *)(DAT_00678a02 + _f.local_28 * 2) * 0x280 + *(short *)(track_path + _f.local_28 * 2) + DAT_0067d820);
            if (_f.local_20 >= 0x69 && _f.local_20 <= 0x6d) {
                _f.local_20 -= 0x69;
                _f.local_1c = *(unsigned char *)((char *)&_f.local_c + _f.local_20);
            }
            else {
                if (_f.local_20 == 0x70) {
                    *(int *)(DAT_00647490 + _f.local_10 * 4) = 0x70;
                }
                else {
                    *(int *)(DAT_00647490 + _f.local_10 * 4) = 0;
                }
            }
            _f.local_14++;
            if ((DAT_00662c78 + 0) <= _f.local_14) {
                _f.local_14 = 0;
                _f.local_24 = (*(short *)(DAT_006811aa + (_f.local_28 >> 1) * 0xe) - 0x7d0) / 0x1388;
                _f.local_24 = (_f.local_24 < 4 ? _f.local_24 : 4) > 0 ? (_f.local_24 < 4 ? _f.local_24 : 4) : 0;
                *(char *)(DAT_00651110 + _f.local_18) = *(char *)((char *)&_f.local_c + _f.local_24);
                _f.local_18++;
            }
            _f.local_24 = (*(short *)(DAT_006811aa + (_f.local_28 >> 1) * 0xe) - 0x7d0) / 0x1388;
            _f.local_24 = (_f.local_24 < 4 ? _f.local_24 : 4) > 0 ? (_f.local_24 < 4 ? _f.local_24 : 4) : 0;
            if (_f.local_4 != _f.local_24) {
                *(int *)(DAT_00647490 + _f.local_10 * 4) = _f.local_24;
                _f.local_4 = _f.local_24;
            }
            _f.local_10 += 2;
        }
    }
    else {
        restore_screen();
        if (param_1 != 0) {
            load_backdrop("dumrace.pcx", 0x104);
        }
    }
    if (network_mode != 0 && network_player == 0 && ((session_type != 5 && race_view_on != 0) || session_type == 5)) {
        FUN_00531890(1, 0xfe, 0);
    }
    if (param_1 == 0) {
    }
    else {
        FUN_004a1840();
        draw_race_buttons(0xff, 0);
        update_race_panel(0xffff, 0);
        FUN_00481230(0);
        if ((race_flags & 8) != 0) {
            FUN_00409430(0, 0x52, 0x1a9, 0x20, 0x20, (int)DAT_006daf00);
        }
        if (network_mode != 0) {
            if (network_player == 0) {
                FUN_00494590(0, 0);
            }
            else {
                FUN_00494590(0, 0);
            }
        }
        else {
            FUN_00494590(0, 0);
        }
    }
}
