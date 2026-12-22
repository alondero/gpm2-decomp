// MATCH: exact
// Oracle function at virtual address 0x00508950.

extern char DAT_0053e890[];
extern char DAT_0053e891;
extern char DAT_0053e892;
extern char DAT_0053e893;
extern char DAT_0053e894;
extern char DAT_0053e895[];
extern char DAT_00542310[];
extern unsigned char DAT_00542311;
extern unsigned char DAT_00542312;
extern char DAT_00542313;
extern char DAT_00542314;
extern char DAT_0054e7fa;
extern char DAT_0055d6a0[];
extern char DAT_0055dc20[];
extern char DAT_0055dc40[];
extern char DAT_0056c820[];
extern char DAT_0056c821;
extern int DAT_0057b2ca;
extern char network_player[];
extern int DAT_0057b2f6;
extern int DAT_0057b3cc;
extern char DAT_0069c94c;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int DAT_0071b944;
extern int DAT_0071b994;
extern int DAT_0071b998;
extern int DAT_0071b99c;
struct block_32 { char bytes[32]; };
extern int show_message();
extern int send_packet();
extern int FUN_005072d0();
extern int close_notice();
extern int FUN_00509060();
extern int FUN_005094c0();
extern int FUN_00509780();
extern int log_network_text();
extern int FUN_00509c50();
extern int __fastcall FUN_0053a060(int, int, int, int);
extern int __fastcall FUN_0053a110(int, int, int, int);
extern int __fastcall FUN_0053a1d0(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();

void FUN_00508950(void)
{
#pragma pack(push, 1)
    struct {
        int local_48;
        char local_44;
        char local_43;
        char pad_1[2];
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        char local_28[2];
        int local_26;
        int local_22;
        char pad_2[10];
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_3c = *(int *)(DAT_0057b2ca + 0x866);
    _f.local_38 = 0;
    _f.local_c = 0;
    _f.local_4 = 0;
    _f.local_40 = 0;
    _f.local_14 = 0;
    do {
        (*(int (__fastcall *)(int, int))*(int *)(_f.local_3c + 0x24))(_f.local_3c, 0x83);
        _f.local_34 = FUN_0053a060(_f.local_3c, (int)DAT_0055d6a0, 5, 0xc8);
    } while (*(unsigned char *)DAT_0055d6a0 == 0xab && ++_f.local_14 < 0xa);
LAB_005089ce:
    ;
    if (_f.local_34 != 0) {
        log_network_text("Didn't read 5 bytes for header.");
        _f.local_2c = 0;
        _f.local_14 = 0;
        do {
            memcpy((int)(DAT_00542310 + _f.local_2c), (int)DAT_0055d6a0, *(int *)(_f.local_3c + 0x18));
            _f.local_2c = (int)((unsigned int)(*(int *)(_f.local_3c + 0x18)) + _f.local_2c);
            if (_f.local_2c < 5) {
                _f.local_34 = FUN_0053a060(_f.local_3c, (int)DAT_0055d6a0, 5 - _f.local_2c, 0xc8);
            }
        } while (_f.local_2c < 5 && ++_f.local_14 < 0xa);
    LAB_00508a5b:
        ;
        if (_f.local_2c != 5) {
            log_network_text("Could not read 5 byte with retries, exiting...");
            return;
        }
    }
    else {
        memcpy((int)DAT_00542310, (int)DAT_0055d6a0, 5);
    }
    if ((unsigned int)*(int *)(_f.local_3c + 0x18) > 0) {
        _f.local_40 = *(char *)DAT_00542310;
        _f.local_c = DAT_00542311;
        _f.local_4 = DAT_00542312;
        _f.local_8 = DAT_00542313;
        _f.local_10 = DAT_00542314;
        if (_f.local_40 > 5) {
            _f.local_40 -= 5;
        }
        if ((unsigned int)_f.local_40 > 0x500) {
        }
        else {
            _f.local_34 = FUN_0053a060(_f.local_3c, (int)DAT_0055d6a0, _f.local_40, 0xc8);
            if (_f.local_34 != 0) {
                log_network_text("Didn't read size bytes in body.");
                _f.local_2c = 0;
                _f.local_14 = 0;
                do {
                    memcpy((int)(DAT_00542310 + _f.local_2c), (int)DAT_0055d6a0, *(int *)(_f.local_3c + 0x18));
                    _f.local_2c = (int)((unsigned int)(*(int *)(_f.local_3c + 0x18)) + _f.local_2c);
                    if (_f.local_40 > _f.local_2c) {
                        _f.local_34 = FUN_0053a060(_f.local_3c, (int)DAT_0055d6a0, _f.local_40 - _f.local_2c, 0xc8);
                    }
                } while (_f.local_40 > _f.local_2c && ++_f.local_14 < 0xa);
            LAB_00508b97:
                ;
                if (_f.local_40 != _f.local_2c) {
                    log_network_text("Could not read the msg body with retries, exiting...");
                    return;
                }
            }
            else {
                memcpy((int)DAT_00542310, (int)DAT_0055d6a0, _f.local_40);
            }
            if ((unsigned int)*(int *)(_f.local_3c + 0x18) > 0) {
                *(char *)(DAT_00542310 + *(int *)(_f.local_3c + 0x18)) = 0;
            }
            _f.local_c <<= 8;
            _f.local_4 &= 0xff;
            _f.local_c += _f.local_4;
            *(char *)DAT_0053e890 = _f.local_40 + 5;
            DAT_0053e891 = 0;
            DAT_0053e892 = 0;
            DAT_0053e893 = (char)_f.local_8;
            DAT_0053e894 = (char)_f.local_10;
            if (_f.local_40 < 1) {
                *(char *)DAT_0056c820 = 0xa1;
                FUN_0053a110(_f.local_3c, (int)DAT_0056c820, 2, 0xc8);
                log_network_text("Error in Size.");
            }
            else {
                for (_f.local_30 = 0; _f.local_30 < _f.local_40; _f.local_30++) {
                    *(char *)(DAT_0053e895 + _f.local_30) = *(char *)(DAT_00542310 + _f.local_30);
                }
                _f.local_38 = FUN_0053a1d0(_f.local_40 + 5, 0, (int)DAT_0053e890) & 0xffff;
                if (_f.local_c != _f.local_38) {
                    *(char *)DAT_0056c820 = 0xa1;
                    FUN_0053a110(_f.local_3c, (int)DAT_0056c820, 2, 0xc8);
                    log_network_text("Error in Send.");
                }
                else {
                    *(char *)DAT_0056c820 = 0x97;
                    DAT_0056c821 = (char)_f.local_10;
                    FUN_0053a110(_f.local_3c, (int)DAT_0056c820, 2, 0xc8);
                    switch (_f.local_10) {
                    case 7:
                        if (*(int *)network_player != 0) {
                            DAT_0057b3cc = 0;
                            DAT_0054e7fa = 1;
                            FUN_00509060(1, 0);
                            return;
                        }
                    case 1:
                        log_network_text("Baton = YES");
                        DAT_0057b3cc = 0;
                        DAT_0054e7fa = 1;
                        if (DAT_0071b994 > 0) {
                            DAT_0071b994++;
                            if (DAT_0071b994 > 5 && DAT_0071b99c == 0) {
                                DAT_0071b994 = 0;
                                DAT_0071b998 = 0;
                                DAT_0071b99c = 0;
                                close_notice();
                                LoadStringA(app_instance, 0x3b63, (int)text_buffer, 0xff);
                                _f.local_48 = (int)text_buffer;
                                show_message(main_window, _f.local_48, "Grand Prix Manager 2", 0);
                                DAT_0071b944 = 1;
                                FUN_005094c0(0x64, 0x64);
                                if (*(int *)network_player != 0) {
                                    _f.local_44 = *(char *)network_player;
                                    _f.local_43 = DAT_0069c94c;
                                    send_packet(0x72, 0, 0xfc, 0, (int)&_f.local_44, 2);
                                }
                            }
                            else {
                                if (DAT_0071b994 == 2 && *(int *)network_player == 0) {
                                    FUN_00509060(0xa, 0);
                                }
                            }
                        }
                        FUN_00509780();
                        return;
                    case 0xa:
                        if (*(int *)network_player == 0) {
                            DAT_0071b99c = 1;
                            return;
                        }
                        return;
                    case 4:
                        log_network_text("In M_ZMODEM_REC");
                        *(struct block_32 *)DAT_0055dc20 = *(struct block_32 *)((char *)&DAT_0053e891 + 4);
                        FUN_00509c50();
                        return;
                    case 2:
                        FUN_005072d0((int)(DAT_0053e890 + 5), (int)(DAT_0053e890 + 0x17));
                        return;
                    case 3:
                        if (_f.local_8 == 0x63) {
                            log_network_text("In M_SPLIT_MESSAGE_END");
                            FUN_005072d0((int)DAT_0055dc40, (int)(DAT_0055dc40 + 0x12));
                        }
                        else {
                            log_network_text("In M_SPLIT_MESSAGE");
                            memcpy((int)(DAT_0055dc40 + _f.local_8 * 0x78), (int)(DAT_0053e890 + 5), 0x78);
                        }
                        return;
                    case 5:
                    case 6:
                        if (_f.local_40 > 0x78) {
                            _f.local_40 = 0x78;
                        }
                        _f.local_26 = *(unsigned char *)DAT_0053e895;
                        _f.local_22 = _f.local_40 - 1;
                        (*(int (*)())DAT_0057b2f6)((int)_f.local_28, (int)(DAT_0053e890 + 6));
                        return;
                    }
                }
            }
        }
    }
}
