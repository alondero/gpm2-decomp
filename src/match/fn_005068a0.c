// MATCH: exact
// Oracle function at virtual address 0x005068a0.

extern char DAT_00542310[];
extern char DAT_00542311;
extern char DAT_0054e6c0[];
extern int DAT_0054e7f2;
extern int DAT_0054e7f6;
extern char DAT_0054e800[];
extern char DAT_0055d414;
extern char DAT_0055dc20[];
extern int DAT_0055dc38;
extern int DAT_0055dc3c;
extern int network_player;
extern int DAT_0071b974;
extern char DAT_0071ba80[];
extern int send_packet();
extern int wait_for_network();
extern int FUN_00509060();
extern int FUN_00509fa0();
__declspec(dllimport) int __stdcall Sleep(int);
__declspec(dllimport) int __stdcall _hread(int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
extern int free();
extern int malloc();
extern int sprintf();
extern int strcpy();
extern int strrchr();

void send_file(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        char local_d4[200];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    goto LAB_00506937;
    strcpy((int)DAT_0054e800, param_2);
    _f.local_4 = strrchr(param_2, 0x5c);
    if (_f.local_4 != 0) {
        strcpy((int)DAT_0055dc20, _f.local_4 + 1);
    }
    else {
        strcpy((int)DAT_0055dc20, param_2);
    }
    DAT_0055dc38 = param_3;
    DAT_0055dc3c = param_1;
    DAT_0071b974 = 0;
    DAT_0055d414 = 0;
    FUN_00509060(4, 0);
    return;
LAB_00506937:
    ;
    goto LAB_005069e7;
    _f.local_4 = strrchr(param_2, 0x5c);
    if (_f.local_4 != 0) {
        _f.local_4++;
    }
    else {
        _f.local_4 = param_2;
    }
    sprintf((int)_f.local_d4, "%sTempFile.Pl%d", (int)(DAT_0054e6c0 + 0x34), network_player);
    FUN_00509fa0(param_2, (int)_f.local_d4);
    *(char *)DAT_00542310 = 2;
    DAT_00542311 = (char)param_3;
    sprintf((int)(DAT_00542310 + 2), (int)DAT_0071ba80, network_player);
    send_packet(0x17, 0, param_1, 0, (int)DAT_00542310, 0x80);
    return;
LAB_005069e7:
    ;
    _f.local_dc = _lopen(param_2, 0x10);
    _f.local_c = _llseek(_f.local_dc, 0, 2);
    _f.local_8 = DAT_0054e7f6;
    _f.local_e0 = malloc(DAT_0054e7f6 + 3);
    if (_f.local_e0 != 0) {
        send_packet(0x63, 0, param_1, 0, (int)&_f.local_d8, 1);
        wait_for_network(0x7d0);
        _f.local_d8 = 0;
        *(char *)(_f.local_e0) = 3;
        *(char *)(_f.local_e0 + 1) = (char)param_3;
        _llseek(_f.local_dc, 0, 0);
        do {
            *(char *)(_f.local_e0 + 2) = (char)_f.local_d8;
            _f.local_e4 = _hread(_f.local_dc, _f.local_e0 + 3, _f.local_8);
            if (_f.local_8 != _f.local_e4) {
                *(char *)(_f.local_e0 + 2) = *(unsigned char *)(_f.local_e0 + 2) | 0x80;
            }
            send_packet(0x17, 0, param_1, 0, _f.local_e0, _f.local_e4 + 3);
            _f.local_d8++;
            if (DAT_0054e7f2 == 2) {
                Sleep(0x14);
            }
        } while (_f.local_8 == _f.local_e4);
    }
    free(_f.local_e0);
    _lclose(_f.local_dc);
}
