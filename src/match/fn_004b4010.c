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
extern int add_d_sound();
extern int add_and_sound();
extern int add_t_sound();
extern int add_number_sound();
extern int add_lap_sound();
extern int add_fpits_sound();
extern int add_pit_sound();
extern int add_fover_sound();
extern int add_fspin_sound();
extern int add_fblow_sound();
extern int add_ftyre_sound();
extern int add_ftwoc_sound();
extern int add_ftens_sound();
extern int add_fcheq_sound();
extern int add_false_sound();
extern int add_stall_sound();
extern int add_reti_sound();
extern int add_pass_sound();
extern int add_early_sound();
extern int add_midd_sound();
extern int add_endd_sound();
extern int add_weat_sound();
extern int add_form_sound();
extern int add_qual_sound();
extern int add_intro_sound();
extern int add_seas_sound();
extern int add_send_sound();
extern int add_race_sound();
extern int add_rend_sound();
extern int add_time_sound();
extern int add_ord_sound();
extern int add_th_sound();
extern int FUN_004b7ef0();
extern int add_g_sound();
extern int FUN_004b81e0();
extern int send_packet();
extern int rand();

void play_commentary(int kind, int flags, int number, int number_2, int number_3, int number_4, int number_5)
{
#pragma pack(push, 1)
    struct {
        int kind;
        int flags;
        int number;
        int number_2;
        int number_3;
        int number_4;
        int number_5;
        int roll;
    } _f;
#pragma pack(pop)

    if ((flags & 1) == 0 && DAT_007191ec != 0) {
    }
    else {
        DAT_0061b260 = 0;
        switch (kind) {
        case 0x33:
            if (number_2 < 0) {
                return;
            }
            switch (number) {
            case 1:
            case 3:
                if (rand() * 2 / 0x7fff == 0) {
                    number++;
                }
                break;
            case 5:
                _f.roll = (rand() << 2) / 0x7fff;
                if (_f.roll < 3) {
                    number += _f.roll;
                }
                else {
                    number = 0xf;
                }
                break;
            case 0xb:
                _f.roll = rand() * 9 / 0x7fff;
                if (_f.roll < 4) {
                    number += _f.roll;
                }
                else {
                    if (_f.roll < 8) {
                        number = _f.roll + 0x17;
                    }
                    else {
                        number = 0x17;
                    }
                }
                break;
            case 0x10:
                number += rand() * 3 / 0x7fff;
                break;
            case 0x20:
                _f.roll = rand() * 5 / 0x7fff;
                if (_f.roll < 4) {
                    number += _f.roll;
                }
                else {
                    number = 0x27;
                }
                break;
            default:
                break;
            }
            switch (number) {
            case 1:
                add_d_sound(number_2, 0);
                add_lap_sound(number, 1, 1);
                FUN_004b7ef0(number_3, 1);
                add_lap_sound(number, 1, 2);
                break;
            case 2:
            case 0x11:
            case 0x12:
            case 0x24:
            case 0x29:
                add_d_sound(number_2, 0);
                add_lap_sound(number, 1, 0);
                break;
            case 3:
                add_d_sound(number_2, 0);
                add_lap_sound(number, 1, 0);
                add_th_sound(number_3, 1);
                break;
            case 4:
                add_d_sound(number_2, 0);
                add_th_sound(number_3, 1);
                break;
            case 0x13:
                return;
            case 5:
            case 0x23:
                add_t_sound(number_2, 0);
                add_lap_sound(number, 1, 0);
                break;
            case 6:
                add_t_sound(number_2, 0);
                add_lap_sound(number - 1, 1, 0);
                add_t_sound(number_3, 1);
                add_lap_sound(number, 1, 0);
                break;
            case 7:
            case 0x21:
            case 0x22:
            case 0x25:
            case 0x27:
                add_number_sound(number_5, 0);
                add_lap_sound(number, 1, 0);
                break;
            case 0x1d:
                return;
            case 9:
            case 0xa:
            case 0x1e:
                add_d_sound(number_2, 0);
                add_th_sound(number_3, 1);
                add_lap_sound(number, 1, 0);
                break;
            case 0xb:
            case 0xc:
                add_d_sound(number_2, 0);
                add_d_sound(number_3, 1);
                add_and_sound(number_4, 1);
                add_lap_sound(number, 1, 0);
                break;
            case 0xd:
            case 0x16:
                add_d_sound(number_2, 0);
                add_number_sound(number_5, 1);
                add_lap_sound(number, 1, 0);
                break;
            case 0xe:
                add_d_sound(number_2, 0);
                add_d_sound(number_3, 1);
                add_d_sound(number_4, 1);
                add_lap_sound(number, 1, 0);
                break;
            case 0xf:
                add_t_sound(number_2, 0);
                add_t_sound(number_3, 1);
                add_t_sound(number_4, 1);
                add_lap_sound(0xe, 1, 0);
                break;
            case 0x10:
                add_lap_sound(number, 0, 1);
                add_number_sound(number_4, 1);
                add_d_sound(number_2, 1);
                add_lap_sound(number, 1, 2);
                FUN_004b7ef0(number_3, 1);
                add_lap_sound(number, 1, 3);
                break;
            case 0x17:
                add_d_sound(number_2, 0);
                add_and_sound(number_3, 1);
                add_lap_sound(number, 1, 0);
                break;
            case 0x1b:
                add_lap_sound(number, 0, 0);
                add_number_sound(number_5 + 1, 1);
                break;
            case 0x1c:
                add_lap_sound(number, 0, 0);
                break;
            case 0x20:
                add_lap_sound(number, 0, 1);
                add_number_sound(number_5, 1);
                add_lap_sound(number, 1, 2);
                add_g_sound(number_3, 1);
                break;
            case 0x28:
                add_d_sound(number_2, 0);
                add_lap_sound(number, 1, 0);
                break;
            }
            break;
        case 0x34:
            if (number_2 < 0) {
                return;
            }
            number = DAT_00719388;
            DAT_00719388++;
            if (DAT_00719388 > 5) {
                DAT_00719388 = 1;
            }
            switch (number) {
            case 3:
                add_t_sound(number_3, 0);
                add_fpits_sound(number, 1, 0);
                break;
            default:
                add_d_sound(number_2, 0);
                add_fpits_sound(number, 1, 0);
                break;
            }
            break;
        case 0x35:
            if (number_2 < 0) {
                return;
            }
            number = DAT_0071938c;
            DAT_0071938c++;
            if (DAT_0071938c > 5) {
                DAT_0071938c = 2;
            }
            switch (number) {
            case 4:
                add_t_sound(number_3, 0);
                add_and_sound(number_2, 1);
                add_ftens_sound(number, 1);
                break;
            case 5:
                add_t_sound(number_3, 0);
                add_ftens_sound(number, 1);
                break;
            default:
                add_d_sound(number_2, 0);
                add_ftens_sound(number, 1);
                break;
            }
            break;
        case 0x36:
            if (number_2 < 0) {
                return;
            }
            number = DAT_00719390;
            DAT_00719390++;
            if (DAT_00719390 > 5) {
                DAT_00719390 = 1;
            }
            add_fcheq_sound(number, 0);
            break;
        case 0x37:
            if (number_2 < 0) {
                return;
            }
            number = DAT_00719394;
            DAT_00719394++;
            if (DAT_00719394 > 6) {
                DAT_00719394 = 1;
            }
            switch (number) {
            case 1:
            case 4:
            case 5:
                add_d_sound(number_2, 0);
                add_fover_sound(number, 1, 0);
                break;
            default:
                add_fover_sound(number, 0, 0);
                break;
            }
            break;
        case 0x38:
            if (number_2 < 0) {
                return;
            }
            number = DAT_00719398;
            DAT_00719398++;
            if (DAT_00719398 > 0xc) {
                DAT_00719398 = 7;
            }
            add_d_sound(number_2, 0);
            add_fover_sound(number, 1, 0);
            break;
        case 0x39:
            if (number_2 < 0) {
                return;
            }
            number = DAT_0071939c;
            DAT_0071939c++;
            if (DAT_0071939c > 9) {
                DAT_0071939c = 1;
            }
            switch (number) {
            case 4:
            case 5:
                add_fspin_sound(number, 0);
                add_d_sound(number_2, 1);
                add_fspin_sound(1, 1);
                break;
            case 6:
            case 8:
                add_fspin_sound(number, 0);
                add_d_sound(number_2, 1);
                add_fspin_sound(3, 1);
                break;
            default:
                add_d_sound(number_2, 0);
                add_fspin_sound(number, 1);
                break;
            }
            break;
        case 0x3a:
            if (number_2 < 0) {
                return;
            }
            number = DAT_007193a0;
            DAT_007193a0++;
            if (DAT_007193a0 > 7) {
                DAT_007193a0 = 1;
            }
            switch (number) {
            case 1:
            case 2:
                add_fblow_sound(number, 0);
                add_d_sound(number_2, 1);
                add_fspin_sound(1, 1);
                break;
            case 3:
                add_d_sound(number_2, 0);
                add_fspin_sound(1, 1);
                add_fblow_sound(number, 1);
                break;
            case 4:
            case 5:
                add_fblow_sound(number, 0);
                break;
            default:
                add_d_sound(number_2, 0);
                add_fblow_sound(number, 1);
                break;
            }
            break;
        case 0x3b:
            if (number_2 < 0) {
                return;
            }
            number = DAT_007193a4;
            DAT_007193a4++;
            if (DAT_007193a4 > 5) {
                DAT_007193a4 = 1;
            }
            switch (number) {
            case 1:
            case 4:
                add_ftyre_sound(number, 0, 0);
                add_d_sound(number_2, 1);
                add_fspin_sound(1, 1);
                break;
            case 2:
                add_d_sound(number_2, 0);
                add_fspin_sound(1, 1);
                add_ftyre_sound(number, 1, 0);
                break;
            default:
                add_d_sound(number_2, 0);
                add_ftyre_sound(number, 1, 0);
                break;
            }
            break;
        case 0x3c:
            if (number_2 < 0) {
                return;
            }
            if (number_3 < 0) {
                return;
            }
            number = DAT_007193a8;
            DAT_007193a8++;
            if (DAT_007193a8 > 9) {
                DAT_007193a8 = 1;
            }
            switch (number) {
            case 1:
                add_d_sound(number_2, 0);
                add_and_sound(number_3, 1);
                add_ftwoc_sound(number, 1);
                add_ftwoc_sound(2, 1);
                break;
            case 3:
            case 4:
            case 6:
            case 7:
                add_d_sound(number_2, 0);
                add_and_sound(number_3, 1);
                add_ftwoc_sound(number, 1);
                break;
            case 8:
            case 9:
                add_d_sound(number_3, 0);
                add_ftwoc_sound(number, 1);
                break;
            default:
                add_ftwoc_sound(number, 0);
                break;
            }
            break;
        case 0x3d:
            if (number_2 < 0) {
                return;
            }
            switch (number) {
            case 2:
                add_ord_sound(number, 0);
                add_d_sound(number_2, 1);
                add_ord_sound(3, 1);
                break;
            default:
                add_d_sound(number_2, 0);
                add_ord_sound(number, 1);
                break;
            }
            break;
        case 0x3e:
            if (number_2 < 0) {
                return;
            }
            switch (number) {
            case 1:
                number = rand() * 3 / 0x7fff + 1;
                break;
            case 4:
                number = rand() * 6 / 0x7fff + 5;
                break;
            case 0xd:
                if (rand() * 2 / 0x7fff == 0) {
                    number = 0x15;
                }
                break;
            case 0x13:
                if (rand() * 2 / 0x7fff == 0) {
                    number = 0x17;
                }
                break;
            case 0x11:
                if (rand() * 2 / 0x7fff == 0) {
                    number = 0x16;
                }
                break;
            case 0x18:
                if (rand() * 2 / 0x7fff == 0) {
                    number++;
                }
                break;
            }
            switch (number) {
            case 3:
            case 0xa:
                add_pit_sound(number, 0, 0);
                break;
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                add_pit_sound(4, 0, 0);
                add_d_sound(number_2, 1);
                add_pit_sound(number, 1, 0);
                break;
            case 0x17:
                add_t_sound(number_3, 0);
                add_pit_sound(number, 1, 0);
                break;
            case 0x1c:
                return;
            default:
                add_d_sound(number_2, 0);
                add_pit_sound(number, 1, 0);
                break;
            }
            break;
        case 0x3f:
            if (number_2 < 0) {
                return;
            }
            if (rand() * 2 / 0x7fff == 0) {
                number++;
            }
            add_d_sound(number_2, 0);
            add_false_sound(number, 1);
            break;
        case 0x40:
            if (number_2 < 0) {
                return;
            }
            add_d_sound(number_2, 0);
            add_stall_sound(1, 1);
            break;
        case 0x41:
            if (number_2 < 0) {
                return;
            }
            switch (number) {
            case 1:
                if (rand() * 2 / 0x7fff == 0) {
                    number++;
                }
                break;
            case 7:
                number += rand() * 3 / 0x7fff;
                break;
            case 0xa:
                if (rand() * 2 / 0x7fff == 0) {
                    number = 0x23;
                }
                break;
            case 0xd:
                number += rand() * 3 / 0x7fff;
                if (number == 0xf) {
                    number++;
                }
                break;
            }
            switch (number) {
            case 0xa:
            case 0xb:
            case 0xc:
            case 0x13:
            case 0x23:
                add_time_sound(number, 0, 0);
                break;
            case 0xd:
            case 0xe:
            case 0x10:
            case 0x12:
            case 0x1f:
                add_number_sound(number_2, 0);
                add_time_sound(number, 1, 0);
                break;
            case 0x18:
                add_d_sound(number_2, 0);
                add_th_sound(number_3, 1);
                add_time_sound(number, 1, 0);
                break;
            case 0xf:
            case 0x11:
                return;
            case 0x16:
                add_d_sound(number_2, 0);
                add_number_sound(number_3, 1);
                add_time_sound(number, 1, 0);
                break;
            case 0x1b:
                add_t_sound(number_2, 0);
                add_and_sound(number_3, 1);
                add_time_sound(number, 1, 0);
                break;
            default:
                add_d_sound(number_2, 0);
                add_time_sound(number, 1, 0);
                break;
            }
            break;
        case 0x42:
            if (number_2 < 0) {
                return;
            }
            if (number_3 < 0) {
                return;
            }
            if (number_4 < 0) {
                return;
            }
            switch (number) {
            case 2:
                if (rand() * 2 / 0x7fff == 0) {
                    number = 0xf;
                }
                break;
            case 3:
                if (rand() * 2 / 0x7fff == 0) {
                    number = 0xb;
                }
                break;
            }
            switch (number) {
            case 1:
            case 2:
            case 4:
            case 0xf:
                add_number_sound(number_2, 0);
                add_reti_sound(number, 1, 0);
                break;
            case 3:
                add_d_sound(number_2, 0);
                add_d_sound(number_3, 1);
                add_and_sound(number_4, 1);
                add_reti_sound(number, 1, 0);
                break;
            case 0xb:
                add_d_sound(number_2, 0);
                add_fspin_sound(1, 1);
                add_d_sound(number_3, 1);
                add_fspin_sound(1, 1);
                add_reti_sound(number, 1, 0);
                break;
            case 0x11:
            case 0x12:
            case 0x14:
                add_t_sound(number_2, 0);
                add_reti_sound(number, 1, 0);
                break;
            default:
                add_d_sound(number_2, 0);
                add_reti_sound(number, 1, 0);
                break;
            }
            break;
        case 0x43:
            if (number_2 < 0) {
                return;
            }
            if (number_3 < 0) {
                return;
            }
            switch (number) {
            case 1:
                _f.roll = rand() * 0xf / 0x7fff;
                if (_f.roll < 4) {
                    number += _f.roll;
                }
                else {
                    if (_f.roll == 4) {
                        number = 8;
                    }
                    else {
                        if (_f.roll < 0xb) {
                            number = rand() * 6 / 0x7fff + 0xc;
                        }
                        else {
                            if (_f.roll < 0xd) {
                                number = rand() * 2 / 0x7fff + 0x13;
                            }
                            else {
                                number = 0x17;
                            }
                        }
                    }
                }
                break;
            case 5:
                number += rand() * 3 / 0x7fff;
                break;
            }
            switch (number) {
            case 3:
                add_pass_sound(number, 0);
                break;
            case 4:
            case 5:
            case 0x12:
                add_d_sound(number_2, 0);
                add_and_sound(number_3, 1);
                add_pass_sound(number, 1);
                break;
            case 6:
            case 7:
            case 0xc:
            case 0x13:
                add_d_sound(number_3, 0);
                add_pass_sound(number, 1);
                break;
            case 0xf:
                add_d_sound(number_2, 0);
                add_th_sound(number_4, 1);
                add_pass_sound(number, 1);
                break;
            case 0x11:
                add_d_sound(number_2, 0);
                add_th_sound(number_4, 1);
                add_and_sound(number_3, 1);
                add_pass_sound(number, 1);
                break;
            default:
                add_d_sound(number_2, 0);
                add_pass_sound(number, 1);
                break;
            }
            break;
        case 0x44:
            if (number_2 < 0) {
                return;
            }
            switch (number) {
            case 1:
                add_early_sound(number, 0, 0);
                break;
            case 7:
            case 8:
                add_t_sound(number_2, 0);
                add_early_sound(number, 1, 0);
                break;
            default:
                add_d_sound(number_2, 0);
                add_early_sound(number, 1, 0);
                break;
            }
            break;
        case 0x45:
            if (number_2 < 0) {
                return;
            }
            switch (number) {
            case 1:
            case 6:
            case 0xd:
                add_midd_sound(number, 0, 0);
                break;
            case 3:
                add_d_sound(number_2, 0);
                add_th_sound(number_3, 1);
                add_midd_sound(number, 1, 0);
                break;
            case 4:
                add_midd_sound(number, 0, 1);
                add_th_sound(number_2, 1);
                add_midd_sound(number, 1, 2);
                add_d_sound(number_3, 1);
                add_midd_sound(number, 1, 3);
                break;
            default:
                add_d_sound(number_2, 0);
                add_midd_sound(number, 1, 0);
                break;
            }
            break;
        case 0x46:
            if (number_2 < 0) {
                return;
            }
            switch (number) {
            case 6:
                number += rand() * 3 / 0x7fff;
                break;
            case 9:
            case 0xb:
            case 0x16:
                number += rand() * 2 / 0x7fff;
                break;
            }
            switch (number) {
            case 1:
            case 0xe:
            case 0xf:
            case 0x10:
            case 0x11:
            case 0x12:
                add_t_sound(number_2, 0);
                add_endd_sound(number, 1, 0);
                break;
            case 7:
                add_t_sound(number_3, 0);
                add_endd_sound(number, 1, 0);
                break;
            case 3:
            case 5:
                add_d_sound(number_2, 0);
                add_th_sound(number_3, 1);
                add_endd_sound(number, 1, 0);
                break;
            case 9:
                add_endd_sound(number, 0, 1);
                FUN_004b7ef0(number_2, 1);
                add_endd_sound(number, 1, 2);
                break;
            case 0xa:
                add_endd_sound(number, 0, 0);
                break;
            case 0xb:
                add_d_sound(number_2, 0);
                add_t_sound(number_3, 1);
                add_endd_sound(number, 1, 0);
                break;
            case 0xd:
                add_d_sound(number_2, 0);
                FUN_004b7ef0(number_3, 1);
                add_endd_sound(number, 1, 0);
                break;
            case 0x15:
            case 0x17:
                add_d_sound(number_2, 0);
                add_number_sound(number_3, 1);
                add_endd_sound(number, 1, 0);
                break;
            case 0x16:
                add_endd_sound(number, 0, 1);
                add_d_sound(number_2, 1);
                add_endd_sound(number, 1, 2);
                add_number_sound(number_3, 1);
                add_endd_sound(number, 1, 3);
                break;
            default:
                add_d_sound(number_2, 0);
                add_endd_sound(number, 1, 0);
                break;
            }
            break;
        case 0x47:
            if (number == 5) {
                number += rand() * 2 / 0x7fff;
            }
            add_weat_sound(number, 0);
            break;
        case 0x48:
            if (number_2 < 0) {
                return;
            }
            if (number_3 < 0) {
                return;
            }
            switch (number) {
            case 1:
            case 3:
                add_d_sound(number_2, 0);
                add_form_sound(number, 1);
                break;
            case 2:
                add_form_sound(number, 0);
                add_d_sound(number_2, 1);
                add_form_sound(3, 1);
                break;
            case 4:
            case 5:
                add_th_sound(number_2, 0);
                add_d_sound(number_3, 1);
                break;
            default:
                add_form_sound(number, 0);
                break;
            }
            break;
        case 0x49:
            if (number_2 < 0) {
                return;
            }
            switch (number) {
            case 3:
                number += rand() * 5 / 0x7fff;
                if (number == 7) {
                    number = 8;
                }
                if (number == 6) {
                    number = 4;
                }
                break;
            case 9:
            case 0xe:
            case 0x13:
                number += rand() * 2 / 0x7fff;
                break;
            }
            switch (number) {
            case 1:
                add_qual_sound(number, 0, 2);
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
                add_d_sound(number_2, 0);
                add_qual_sound(number, 1, 0);
                break;
            case 3:
            case 5:
            case 8:
                add_qual_sound(number, 0, 0);
                add_d_sound(number_2, 1);
                break;
            case 0x11:
                add_number_sound(number_2, 0);
                add_qual_sound(number, 1, 0);
                break;
            case 0x13:
                add_qual_sound(number, 0, 1);
                add_d_sound(number_2, 1);
                add_qual_sound(number, 1, 2);
                break;
            default:
                add_qual_sound(number, 0, 0);
                break;
            }
            break;
        case 0x4a:
            add_intro_sound(number, 0);
            break;
        case 0x4b:
            switch (number) {
            case 2:
                add_seas_sound(number, 0, 1);
                add_th_sound(number_2, 1);
                add_seas_sound(number, 1, 2);
                break;
            default:
                add_seas_sound(number, 0, 0);
                break;
            }
            break;
        case 0x4c:
            switch (number) {
            case 1:
                return;
            case 2:
                add_send_sound(number, 0, 1);
                add_th_sound(number_2, 1);
                add_send_sound(number, 1, 2);
                break;
            case 3:
                add_send_sound(3, 0, 1);
                break;
            case 4:
                add_send_sound(3, 0, 2);
                break;
            case 5:
                add_send_sound(3, 0, 3);
                break;
            case 6:
                add_send_sound(3, 0, 4);
                break;
            default:
                add_send_sound(number, 0, 0);
                break;
            }
            break;
        case 0x4d:
            switch (number) {
            case 1:
                add_race_sound(0, 0, 1);
                add_th_sound(number_2, 1);
                add_race_sound(0, 1, 2);
                break;
            case 3:
                add_race_sound(number, 0, 0);
                add_g_sound(number_2, 1);
                break;
            case 4:
                add_race_sound(3, 0, 0);
                add_g_sound(number_2, 1);
                add_race_sound(3, 1, 2);
                break;
            case 5:
                add_race_sound(3, 0, 0);
                add_g_sound(number_2, 1);
                add_race_sound(3, 1, 3);
                break;
            case 6:
                add_race_sound(3, 0, 0);
                add_g_sound(number_2, 1);
                add_race_sound(3, 1, 4);
                break;
            default:
                add_race_sound(number, 0, 0);
                break;
            }
            break;
        case 0x4e:
            if (number == 5) {
                number += rand() * 3 / 0x7fff;
            }
            switch (number) {
            case 1:
                add_rend_sound(number, 0, 2);
                break;
            case 2:
                add_rend_sound(1, 0, 2);
                add_rend_sound(2, 1, 1);
                break;
            case 3:
                add_rend_sound(1, 0, 2);
                add_rend_sound(2, 1, 2);
                break;
            case 4:
                add_rend_sound(1, 0, 2);
                add_rend_sound(2, 1, 3);
                break;
            case 6:
            case 7:
                add_rend_sound(1, 0, 2);
                add_rend_sound(4, 1, 1);
                add_rend_sound(5, 1, 0);
                break;
            default:
                add_rend_sound(1, 0, 2);
                add_rend_sound(4, 1, 1);
                add_rend_sound(3, 1, 4);
                break;
            }
            break;
        default:
            return;
        }
        if (two_cars_view_on == 0) {
            if (race_view_on == 0 && kind == 0x49 && flags == 1) {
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
        if (network_mode != 0 && (flags & 4) == 0) {
            if (network_player == 0) {
                _f.kind = kind;
                _f.flags = flags;
                _f.number = number;
                _f.number_2 = number_2;
                _f.number_3 = number_3;
                _f.number_4 = number_4;
                _f.number_5 = number_5;
                send_packet(0x52, 0, 0xfe, 0, (int)&_f.kind, 0x1c);
            }
            else {
                if ((flags & 2) == 0) {
                    return;
                }
                flags = 0;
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
