// MATCH: exact
// Oracle function at virtual address 0x004b4010.

extern int network_player;
extern int network_mode;
extern int current_music;
extern char DAT_0061b260;
extern short race_view_on;
extern unsigned char session_type;
extern short two_cars_view_on;
extern unsigned short game_options;
extern int DAT_007191ec;
extern int DAT_00719388;
extern int DAT_0071938c;
extern int DAT_00719390;
extern int DAT_00719394;
extern int DAT_00719398;
extern int DAT_0071939c;
extern int DAT_007193a0;
extern int DAT_007193a4;
extern int DAT_007193a8;
extern int FUN_004b2e70();
extern int FUN_004b6450();
extern int FUN_004b64e0();
extern int FUN_004b6570();
extern int FUN_004b6600();
extern int FUN_004b6680();
extern int FUN_004b67a0();
extern int FUN_004b68c0();
extern int FUN_004b69e0();
extern int FUN_004b6b00();
extern int FUN_004b6b90();
extern int FUN_004b6c20();
extern int FUN_004b6d40();
extern int FUN_004b6dd0();
extern int FUN_004b6e60();
extern int FUN_004b6ef0();
extern int FUN_004b6f80();
extern int FUN_004b7010();
extern int FUN_004b7130();
extern int FUN_004b71c0();
extern int FUN_004b72e0();
extern int FUN_004b7400();
extern int FUN_004b7520();
extern int FUN_004b75b0();
extern int FUN_004b7640();
extern int FUN_004b7720();
extern int FUN_004b77b0();
extern int FUN_004b7890();
extern int FUN_004b79b0();
extern int FUN_004b7ae0();
extern int FUN_004b7c00();
extern int FUN_004b7d20();
extern int FUN_004b7db0();
extern int FUN_004b7ef0();
extern int FUN_004b8150();
extern int FUN_004b81e0();
extern int send_packet();
extern int rand();

void play_commentary(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
#pragma pack(push, 1)
    struct {
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if ((param_2 & 1) == 0 && DAT_007191ec != 0) {
    }
    else {
        DAT_0061b260 = 0;
        switch (param_1) {
        case 0x33:
            if (param_4 < 0) {
                return;
            }
            switch (param_3) {
            case 1:
            case 3:
                if (rand() * 2 / 0x7fff == 0) {
                    param_3++;
                }
                break;
            case 5:
                _f.local_4 = (rand() << 2) / 0x7fff;
                if (_f.local_4 < 3) {
                    param_3 += _f.local_4;
                }
                else {
                    param_3 = 0xf;
                }
                break;
            case 0xb:
                _f.local_4 = rand() * 9 / 0x7fff;
                if (_f.local_4 < 4) {
                    param_3 += _f.local_4;
                }
                else {
                    if (_f.local_4 < 8) {
                        param_3 = _f.local_4 + 0x17;
                    }
                    else {
                        param_3 = 0x17;
                    }
                }
                break;
            case 0x10:
                param_3 += rand() * 3 / 0x7fff;
                break;
            case 0x20:
                _f.local_4 = rand() * 5 / 0x7fff;
                if (_f.local_4 < 4) {
                    param_3 += _f.local_4;
                }
                else {
                    param_3 = 0x27;
                }
                break;
            default:
                break;
            }
            switch (param_3) {
            case 1:
                FUN_004b6450(param_4, 0);
                FUN_004b6680(param_3, 1, 1);
                FUN_004b7ef0(param_5, 1);
                FUN_004b6680(param_3, 1, 2);
                break;
            case 2:
            case 0x11:
            case 0x12:
            case 0x24:
            case 0x29:
                FUN_004b6450(param_4, 0);
                FUN_004b6680(param_3, 1, 0);
                break;
            case 3:
                FUN_004b6450(param_4, 0);
                FUN_004b6680(param_3, 1, 0);
                FUN_004b7db0(param_5, 1);
                break;
            case 4:
                FUN_004b6450(param_4, 0);
                FUN_004b7db0(param_5, 1);
                break;
            case 0x13:
                return;
            case 5:
            case 0x23:
                FUN_004b6570(param_4, 0);
                FUN_004b6680(param_3, 1, 0);
                break;
            case 6:
                FUN_004b6570(param_4, 0);
                FUN_004b6680(param_3 - 1, 1, 0);
                FUN_004b6570(param_5, 1);
                FUN_004b6680(param_3, 1, 0);
                break;
            case 7:
            case 0x21:
            case 0x22:
            case 0x25:
            case 0x27:
                FUN_004b6600(param_7, 0);
                FUN_004b6680(param_3, 1, 0);
                break;
            case 0x1d:
                return;
            case 9:
            case 0xa:
            case 0x1e:
                FUN_004b6450(param_4, 0);
                FUN_004b7db0(param_5, 1);
                FUN_004b6680(param_3, 1, 0);
                break;
            case 0xb:
            case 0xc:
                FUN_004b6450(param_4, 0);
                FUN_004b6450(param_5, 1);
                FUN_004b64e0(param_6, 1);
                FUN_004b6680(param_3, 1, 0);
                break;
            case 0xd:
            case 0x16:
                FUN_004b6450(param_4, 0);
                FUN_004b6600(param_7, 1);
                FUN_004b6680(param_3, 1, 0);
                break;
            case 0xe:
                FUN_004b6450(param_4, 0);
                FUN_004b6450(param_5, 1);
                FUN_004b6450(param_6, 1);
                FUN_004b6680(param_3, 1, 0);
                break;
            case 0xf:
                FUN_004b6570(param_4, 0);
                FUN_004b6570(param_5, 1);
                FUN_004b6570(param_6, 1);
                FUN_004b6680(0xe, 1, 0);
                break;
            case 0x10:
                FUN_004b6680(param_3, 0, 1);
                FUN_004b6600(param_6, 1);
                FUN_004b6450(param_4, 1);
                FUN_004b6680(param_3, 1, 2);
                FUN_004b7ef0(param_5, 1);
                FUN_004b6680(param_3, 1, 3);
                break;
            case 0x17:
                FUN_004b6450(param_4, 0);
                FUN_004b64e0(param_5, 1);
                FUN_004b6680(param_3, 1, 0);
                break;
            case 0x1b:
                FUN_004b6680(param_3, 0, 0);
                FUN_004b6600(param_7 + 1, 1);
                break;
            case 0x1c:
                FUN_004b6680(param_3, 0, 0);
                break;
            case 0x20:
                FUN_004b6680(param_3, 0, 1);
                FUN_004b6600(param_7, 1);
                FUN_004b6680(param_3, 1, 2);
                FUN_004b8150(param_5, 1);
                break;
            case 0x28:
                FUN_004b6450(param_4, 0);
                FUN_004b6680(param_3, 1, 0);
                break;
            }
            break;
        case 0x34:
            if (param_4 < 0) {
                return;
            }
            param_3 = DAT_00719388;
            DAT_00719388++;
            if (DAT_00719388 > 5) {
                DAT_00719388 = 1;
            }
            switch (param_3) {
            case 3:
                FUN_004b6570(param_5, 0);
                FUN_004b67a0(param_3, 1, 0);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b67a0(param_3, 1, 0);
                break;
            }
            break;
        case 0x35:
            if (param_4 < 0) {
                return;
            }
            param_3 = DAT_0071938c;
            DAT_0071938c++;
            if (DAT_0071938c > 5) {
                DAT_0071938c = 2;
            }
            switch (param_3) {
            case 4:
                FUN_004b6570(param_5, 0);
                FUN_004b64e0(param_4, 1);
                FUN_004b6dd0(param_3, 1);
                break;
            case 5:
                FUN_004b6570(param_5, 0);
                FUN_004b6dd0(param_3, 1);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b6dd0(param_3, 1);
                break;
            }
            break;
        case 0x36:
            if (param_4 < 0) {
                return;
            }
            param_3 = DAT_00719390;
            DAT_00719390++;
            if (DAT_00719390 > 5) {
                DAT_00719390 = 1;
            }
            FUN_004b6e60(param_3, 0);
            break;
        case 0x37:
            if (param_4 < 0) {
                return;
            }
            param_3 = DAT_00719394;
            DAT_00719394++;
            if (DAT_00719394 > 6) {
                DAT_00719394 = 1;
            }
            switch (param_3) {
            case 1:
            case 4:
            case 5:
                FUN_004b6450(param_4, 0);
                FUN_004b69e0(param_3, 1, 0);
                break;
            default:
                FUN_004b69e0(param_3, 0, 0);
                break;
            }
            break;
        case 0x38:
            if (param_4 < 0) {
                return;
            }
            param_3 = DAT_00719398;
            DAT_00719398++;
            if (DAT_00719398 > 0xc) {
                DAT_00719398 = 7;
            }
            FUN_004b6450(param_4, 0);
            FUN_004b69e0(param_3, 1, 0);
            break;
        case 0x39:
            if (param_4 < 0) {
                return;
            }
            param_3 = DAT_0071939c;
            DAT_0071939c++;
            if (DAT_0071939c > 9) {
                DAT_0071939c = 1;
            }
            switch (param_3) {
            case 4:
            case 5:
                FUN_004b6b00(param_3, 0);
                FUN_004b6450(param_4, 1);
                FUN_004b6b00(1, 1);
                break;
            case 6:
            case 8:
                FUN_004b6b00(param_3, 0);
                FUN_004b6450(param_4, 1);
                FUN_004b6b00(3, 1);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b6b00(param_3, 1);
                break;
            }
            break;
        case 0x3a:
            if (param_4 < 0) {
                return;
            }
            param_3 = DAT_007193a0;
            DAT_007193a0++;
            if (DAT_007193a0 > 7) {
                DAT_007193a0 = 1;
            }
            switch (param_3) {
            case 1:
            case 2:
                FUN_004b6b90(param_3, 0);
                FUN_004b6450(param_4, 1);
                FUN_004b6b00(1, 1);
                break;
            case 3:
                FUN_004b6450(param_4, 0);
                FUN_004b6b00(1, 1);
                FUN_004b6b90(param_3, 1);
                break;
            case 4:
            case 5:
                FUN_004b6b90(param_3, 0);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b6b90(param_3, 1);
                break;
            }
            break;
        case 0x3b:
            if (param_4 < 0) {
                return;
            }
            param_3 = DAT_007193a4;
            DAT_007193a4++;
            if (DAT_007193a4 > 5) {
                DAT_007193a4 = 1;
            }
            switch (param_3) {
            case 1:
            case 4:
                FUN_004b6c20(param_3, 0, 0);
                FUN_004b6450(param_4, 1);
                FUN_004b6b00(1, 1);
                break;
            case 2:
                FUN_004b6450(param_4, 0);
                FUN_004b6b00(1, 1);
                FUN_004b6c20(param_3, 1, 0);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b6c20(param_3, 1, 0);
                break;
            }
            break;
        case 0x3c:
            if (param_4 < 0) {
                return;
            }
            if (param_5 < 0) {
                return;
            }
            param_3 = DAT_007193a8;
            DAT_007193a8++;
            if (DAT_007193a8 > 9) {
                DAT_007193a8 = 1;
            }
            switch (param_3) {
            case 1:
                FUN_004b6450(param_4, 0);
                FUN_004b64e0(param_5, 1);
                FUN_004b6d40(param_3, 1);
                FUN_004b6d40(2, 1);
                break;
            case 3:
            case 4:
            case 6:
            case 7:
                FUN_004b6450(param_4, 0);
                FUN_004b64e0(param_5, 1);
                FUN_004b6d40(param_3, 1);
                break;
            case 8:
            case 9:
                FUN_004b6450(param_5, 0);
                FUN_004b6d40(param_3, 1);
                break;
            default:
                FUN_004b6d40(param_3, 0);
                break;
            }
            break;
        case 0x3d:
            if (param_4 < 0) {
                return;
            }
            switch (param_3) {
            case 2:
                FUN_004b7d20(param_3, 0);
                FUN_004b6450(param_4, 1);
                FUN_004b7d20(3, 1);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b7d20(param_3, 1);
                break;
            }
            break;
        case 0x3e:
            if (param_4 < 0) {
                return;
            }
            switch (param_3) {
            case 1:
                param_3 = rand() * 3 / 0x7fff + 1;
                break;
            case 4:
                param_3 = rand() * 6 / 0x7fff + 5;
                break;
            case 0xd:
                if (rand() * 2 / 0x7fff == 0) {
                    param_3 = 0x15;
                }
                break;
            case 0x13:
                if (rand() * 2 / 0x7fff == 0) {
                    param_3 = 0x17;
                }
                break;
            case 0x11:
                if (rand() * 2 / 0x7fff == 0) {
                    param_3 = 0x16;
                }
                break;
            case 0x18:
                if (rand() * 2 / 0x7fff == 0) {
                    param_3++;
                }
                break;
            }
            switch (param_3) {
            case 3:
            case 0xa:
                FUN_004b68c0(param_3, 0, 0);
                break;
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                FUN_004b68c0(4, 0, 0);
                FUN_004b6450(param_4, 1);
                FUN_004b68c0(param_3, 1, 0);
                break;
            case 0x17:
                FUN_004b6570(param_5, 0);
                FUN_004b68c0(param_3, 1, 0);
                break;
            case 0x1c:
                return;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b68c0(param_3, 1, 0);
                break;
            }
            break;
        case 0x3f:
            if (param_4 < 0) {
                return;
            }
            if (rand() * 2 / 0x7fff == 0) {
                param_3++;
            }
            FUN_004b6450(param_4, 0);
            FUN_004b6ef0(param_3, 1);
            break;
        case 0x40:
            if (param_4 < 0) {
                return;
            }
            FUN_004b6450(param_4, 0);
            FUN_004b6f80(1, 1);
            break;
        case 0x41:
            if (param_4 < 0) {
                return;
            }
            switch (param_3) {
            case 1:
                if (rand() * 2 / 0x7fff == 0) {
                    param_3++;
                }
                break;
            case 7:
                param_3 += rand() * 3 / 0x7fff;
                break;
            case 0xa:
                if (rand() * 2 / 0x7fff == 0) {
                    param_3 = 0x23;
                }
                break;
            case 0xd:
                param_3 += rand() * 3 / 0x7fff;
                if (param_3 == 0xf) {
                    param_3++;
                }
                break;
            }
            switch (param_3) {
            case 0xa:
            case 0xb:
            case 0xc:
            case 0x13:
            case 0x23:
                FUN_004b7c00(param_3, 0, 0);
                break;
            case 0xd:
            case 0xe:
            case 0x10:
            case 0x12:
            case 0x1f:
                FUN_004b6600(param_4, 0);
                FUN_004b7c00(param_3, 1, 0);
                break;
            case 0x18:
                FUN_004b6450(param_4, 0);
                FUN_004b7db0(param_5, 1);
                FUN_004b7c00(param_3, 1, 0);
                break;
            case 0xf:
            case 0x11:
                return;
            case 0x16:
                FUN_004b6450(param_4, 0);
                FUN_004b6600(param_5, 1);
                FUN_004b7c00(param_3, 1, 0);
                break;
            case 0x1b:
                FUN_004b6570(param_4, 0);
                FUN_004b64e0(param_5, 1);
                FUN_004b7c00(param_3, 1, 0);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b7c00(param_3, 1, 0);
                break;
            }
            break;
        case 0x42:
            if (param_4 < 0) {
                return;
            }
            if (param_5 < 0) {
                return;
            }
            if (param_6 < 0) {
                return;
            }
            switch (param_3) {
            case 2:
                if (rand() * 2 / 0x7fff == 0) {
                    param_3 = 0xf;
                }
                break;
            case 3:
                if (rand() * 2 / 0x7fff == 0) {
                    param_3 = 0xb;
                }
                break;
            }
            switch (param_3) {
            case 1:
            case 2:
            case 4:
            case 0xf:
                FUN_004b6600(param_4, 0);
                FUN_004b7010(param_3, 1, 0);
                break;
            case 3:
                FUN_004b6450(param_4, 0);
                FUN_004b6450(param_5, 1);
                FUN_004b64e0(param_6, 1);
                FUN_004b7010(param_3, 1, 0);
                break;
            case 0xb:
                FUN_004b6450(param_4, 0);
                FUN_004b6b00(1, 1);
                FUN_004b6450(param_5, 1);
                FUN_004b6b00(1, 1);
                FUN_004b7010(param_3, 1, 0);
                break;
            case 0x11:
            case 0x12:
            case 0x14:
                FUN_004b6570(param_4, 0);
                FUN_004b7010(param_3, 1, 0);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b7010(param_3, 1, 0);
                break;
            }
            break;
        case 0x43:
            if (param_4 < 0) {
                return;
            }
            if (param_5 < 0) {
                return;
            }
            switch (param_3) {
            case 1:
                _f.local_4 = rand() * 0xf / 0x7fff;
                if (_f.local_4 < 4) {
                    param_3 += _f.local_4;
                }
                else {
                    if (_f.local_4 == 4) {
                        param_3 = 8;
                    }
                    else {
                        if (_f.local_4 < 0xb) {
                            param_3 = rand() * 6 / 0x7fff + 0xc;
                        }
                        else {
                            if (_f.local_4 < 0xd) {
                                param_3 = rand() * 2 / 0x7fff + 0x13;
                            }
                            else {
                                param_3 = 0x17;
                            }
                        }
                    }
                }
                break;
            case 5:
                param_3 += rand() * 3 / 0x7fff;
                break;
            }
            switch (param_3) {
            case 3:
                FUN_004b7130(param_3, 0);
                break;
            case 4:
            case 5:
            case 0x12:
                FUN_004b6450(param_4, 0);
                FUN_004b64e0(param_5, 1);
                FUN_004b7130(param_3, 1);
                break;
            case 6:
            case 7:
            case 0xc:
            case 0x13:
                FUN_004b6450(param_5, 0);
                FUN_004b7130(param_3, 1);
                break;
            case 0xf:
                FUN_004b6450(param_4, 0);
                FUN_004b7db0(param_6, 1);
                FUN_004b7130(param_3, 1);
                break;
            case 0x11:
                FUN_004b6450(param_4, 0);
                FUN_004b7db0(param_6, 1);
                FUN_004b64e0(param_5, 1);
                FUN_004b7130(param_3, 1);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b7130(param_3, 1);
                break;
            }
            break;
        case 0x44:
            if (param_4 < 0) {
                return;
            }
            switch (param_3) {
            case 1:
                FUN_004b71c0(param_3, 0, 0);
                break;
            case 7:
            case 8:
                FUN_004b6570(param_4, 0);
                FUN_004b71c0(param_3, 1, 0);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b71c0(param_3, 1, 0);
                break;
            }
            break;
        case 0x45:
            if (param_4 < 0) {
                return;
            }
            switch (param_3) {
            case 1:
            case 6:
            case 0xd:
                FUN_004b72e0(param_3, 0, 0);
                break;
            case 3:
                FUN_004b6450(param_4, 0);
                FUN_004b7db0(param_5, 1);
                FUN_004b72e0(param_3, 1, 0);
                break;
            case 4:
                FUN_004b72e0(param_3, 0, 1);
                FUN_004b7db0(param_4, 1);
                FUN_004b72e0(param_3, 1, 2);
                FUN_004b6450(param_5, 1);
                FUN_004b72e0(param_3, 1, 3);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b72e0(param_3, 1, 0);
                break;
            }
            break;
        case 0x46:
            if (param_4 < 0) {
                return;
            }
            switch (param_3) {
            case 6:
                param_3 += rand() * 3 / 0x7fff;
                break;
            case 9:
            case 0xb:
            case 0x16:
                param_3 += rand() * 2 / 0x7fff;
                break;
            }
            switch (param_3) {
            case 1:
            case 0xe:
            case 0xf:
            case 0x10:
            case 0x11:
            case 0x12:
                FUN_004b6570(param_4, 0);
                FUN_004b7400(param_3, 1, 0);
                break;
            case 7:
                FUN_004b6570(param_5, 0);
                FUN_004b7400(param_3, 1, 0);
                break;
            case 3:
            case 5:
                FUN_004b6450(param_4, 0);
                FUN_004b7db0(param_5, 1);
                FUN_004b7400(param_3, 1, 0);
                break;
            case 9:
                FUN_004b7400(param_3, 0, 1);
                FUN_004b7ef0(param_4, 1);
                FUN_004b7400(param_3, 1, 2);
                break;
            case 0xa:
                FUN_004b7400(param_3, 0, 0);
                break;
            case 0xb:
                FUN_004b6450(param_4, 0);
                FUN_004b6570(param_5, 1);
                FUN_004b7400(param_3, 1, 0);
                break;
            case 0xd:
                FUN_004b6450(param_4, 0);
                FUN_004b7ef0(param_5, 1);
                FUN_004b7400(param_3, 1, 0);
                break;
            case 0x15:
            case 0x17:
                FUN_004b6450(param_4, 0);
                FUN_004b6600(param_5, 1);
                FUN_004b7400(param_3, 1, 0);
                break;
            case 0x16:
                FUN_004b7400(param_3, 0, 1);
                FUN_004b6450(param_4, 1);
                FUN_004b7400(param_3, 1, 2);
                FUN_004b6600(param_5, 1);
                FUN_004b7400(param_3, 1, 3);
                break;
            default:
                FUN_004b6450(param_4, 0);
                FUN_004b7400(param_3, 1, 0);
                break;
            }
            break;
        case 0x47:
            if (param_3 == 5) {
                param_3 += rand() * 2 / 0x7fff;
            }
            FUN_004b7520(param_3, 0);
            break;
        case 0x48:
            if (param_4 < 0) {
                return;
            }
            if (param_5 < 0) {
                return;
            }
            switch (param_3) {
            case 1:
            case 3:
                FUN_004b6450(param_4, 0);
                FUN_004b75b0(param_3, 1);
                break;
            case 2:
                FUN_004b75b0(param_3, 0);
                FUN_004b6450(param_4, 1);
                FUN_004b75b0(3, 1);
                break;
            case 4:
            case 5:
                FUN_004b7db0(param_4, 0);
                FUN_004b6450(param_5, 1);
                break;
            default:
                FUN_004b75b0(param_3, 0);
                break;
            }
            break;
        case 0x49:
            if (param_4 < 0) {
                return;
            }
            switch (param_3) {
            case 3:
                param_3 += rand() * 5 / 0x7fff;
                if (param_3 == 7) {
                    param_3 = 8;
                }
                if (param_3 == 6) {
                    param_3 = 4;
                }
                break;
            case 9:
            case 0xe:
            case 0x13:
                param_3 += rand() * 2 / 0x7fff;
                break;
            }
            switch (param_3) {
            case 1:
                FUN_004b7640(param_3, 0, 2);
                break;
            case 2:
            case 4:
            case 6:
            case 7:
            case 9:
            case 0xa:
            case 0xb:
            case 0xe:
            case 0xf:
            case 0x14:
            case 0x16:
                FUN_004b6450(param_4, 0);
                FUN_004b7640(param_3, 1, 0);
                break;
            case 3:
            case 5:
            case 8:
                FUN_004b7640(param_3, 0, 0);
                FUN_004b6450(param_4, 1);
                break;
            case 0x11:
                FUN_004b6600(param_4, 0);
                FUN_004b7640(param_3, 1, 0);
                break;
            case 0x13:
                FUN_004b7640(param_3, 0, 1);
                FUN_004b6450(param_4, 1);
                FUN_004b7640(param_3, 1, 2);
                break;
            default:
                FUN_004b7640(param_3, 0, 0);
                break;
            }
            break;
        case 0x4a:
            FUN_004b7720(param_3, 0);
            break;
        case 0x4b:
            switch (param_3) {
            case 2:
                FUN_004b77b0(param_3, 0, 1);
                FUN_004b7db0(param_4, 1);
                FUN_004b77b0(param_3, 1, 2);
                break;
            default:
                FUN_004b77b0(param_3, 0, 0);
                break;
            }
            break;
        case 0x4c:
            switch (param_3) {
            case 1:
                return;
            case 2:
                FUN_004b7890(param_3, 0, 1);
                FUN_004b7db0(param_4, 1);
                FUN_004b7890(param_3, 1, 2);
                break;
            case 3:
                FUN_004b7890(3, 0, 1);
                break;
            case 4:
                FUN_004b7890(3, 0, 2);
                break;
            case 5:
                FUN_004b7890(3, 0, 3);
                break;
            case 6:
                FUN_004b7890(3, 0, 4);
                break;
            default:
                FUN_004b7890(param_3, 0, 0);
                break;
            }
            break;
        case 0x4d:
            switch (param_3) {
            case 1:
                FUN_004b79b0(0, 0, 1);
                FUN_004b7db0(param_4, 1);
                FUN_004b79b0(0, 1, 2);
                break;
            case 3:
                FUN_004b79b0(param_3, 0, 0);
                FUN_004b8150(param_4, 1);
                break;
            case 4:
                FUN_004b79b0(3, 0, 0);
                FUN_004b8150(param_4, 1);
                FUN_004b79b0(3, 1, 2);
                break;
            case 5:
                FUN_004b79b0(3, 0, 0);
                FUN_004b8150(param_4, 1);
                FUN_004b79b0(3, 1, 3);
                break;
            case 6:
                FUN_004b79b0(3, 0, 0);
                FUN_004b8150(param_4, 1);
                FUN_004b79b0(3, 1, 4);
                break;
            default:
                FUN_004b79b0(param_3, 0, 0);
                break;
            }
            break;
        case 0x4e:
            if (param_3 == 5) {
                param_3 += rand() * 3 / 0x7fff;
            }
            switch (param_3) {
            case 1:
                FUN_004b7ae0(param_3, 0, 2);
                break;
            case 2:
                FUN_004b7ae0(1, 0, 2);
                FUN_004b7ae0(2, 1, 1);
                break;
            case 3:
                FUN_004b7ae0(1, 0, 2);
                FUN_004b7ae0(2, 1, 2);
                break;
            case 4:
                FUN_004b7ae0(1, 0, 2);
                FUN_004b7ae0(2, 1, 3);
                break;
            case 6:
            case 7:
                FUN_004b7ae0(1, 0, 2);
                FUN_004b7ae0(4, 1, 1);
                FUN_004b7ae0(5, 1, 0);
                break;
            default:
                FUN_004b7ae0(1, 0, 2);
                FUN_004b7ae0(4, 1, 1);
                FUN_004b7ae0(3, 1, 4);
                break;
            }
            break;
        default:
            return;
        }
        if (two_cars_view_on == 0) {
            if (race_view_on == 0 && param_1 == 0x49 && param_2 == 1) {
            }
            else {
                if (race_view_on == 0) {
                    return;
                }
                if (session_type == 1 || session_type == 3) {
                    return;
                }
            }
        }
        if (network_mode != 0 && (param_2 & 4) == 0) {
            if (network_player == 0) {
                _f.local_20 = param_1;
                _f.local_1c = param_2;
                _f.local_18 = param_3;
                _f.local_14 = param_4;
                _f.local_10 = param_5;
                _f.local_c = param_6;
                _f.local_8 = param_7;
                send_packet(0x52, 0, 0xfe, 0, (int)&_f.local_20, 0x1c);
            }
            else {
                if ((param_2 & 2) == 0) {
                    return;
                }
                param_2 = 0;
            }
        }
        if ((game_options & 0x100) == 0) {
        }
        else {
            if (DAT_0061b260 == 0) {
                current_music = 0;
                FUN_004b2e70(0x32, 0);
            }
            FUN_004b81e0("do speech");
        }
    }
}
