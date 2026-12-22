// MATCH: exact
// Oracle function at virtual address 0x005391f0.

extern char DAT_005487d4;
extern int DAT_005487d8;
extern int DAT_005487dc;
extern char network_player[];
extern int network_players;
extern char DAT_00589f00[];
extern char DAT_00589f1c[];
extern char DAT_00589f20[];
extern char DAT_00589f21[];
extern int DAT_0069c8b4;
extern int DAT_0069c8c0;
extern char DAT_0069c930[];
extern char DAT_0069c94c;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern char DAT_0071eb24[];
extern char DAT_0071eb58[];
struct block_34 { char bytes[34]; };
extern int FUN_0044cea0();
extern int FUN_0044cfd0();
extern int FUN_0044d030();
extern int FUN_0044d190();
extern int FUN_0044d760();
extern int FUN_005050f0();
extern int FUN_005072d0();
extern int FUN_00507c60();
extern int FUN_00509b10();
extern int FUN_00509e50();
extern int FUN_0050ab30();
extern int FUN_00538260();
extern int FUN_00538730();
extern int FUN_005397a0();
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
extern int memcpy();
extern int sprintf();

void FUN_005391f0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_1b0;
        char pad_1[4];
        int local_1a8;
        char pad_2[200];
        int local_dc;
        char local_d8;
        char local_d7;
        char local_d6;
        char pad_3[5];
        int local_d0;
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_d0 = param_1;
    switch (*(unsigned char *)(param_1)) {
    case 1:
        return;
    case 9:
        FUN_00509e50(0x7f00);
        FUN_0050ab30();
        _f.local_4 = FUN_00538260();
        if (_f.local_4 >= 0) {
            LoadStringA(app_instance, 0x3e98, (int)text_buffer, 0xff);
            _f.local_1b0 = (int)text_buffer;
            sprintf((int)_f.local_cc, _f.local_1b0, *(int *)(DAT_005487d8 + 0x30));
            FUN_0044d760(main_window, (int)_f.local_cc, "Grand Prix Manager 2", 0);
        }
        FUN_00538730();
        return;
    case 4:
        _f.local_d0++;
        _f.local_1a8 = *(unsigned char *)(_f.local_d0);
        _f.local_d0++;
        _f.local_dc = *(unsigned char *)(_f.local_d0);
        _f.local_d0++;
        if (*(unsigned char *)(DAT_0069c930 + _f.local_dc) >= 0x64) {
            *(char *)(DAT_0069c930 + _f.local_dc) = (char)_f.local_1a8;
            *(char *)(DAT_0069c930 + *(unsigned char *)(DAT_00589f21 + _f.local_1a8 * 0x22)) = 0x64;
            *(char *)(DAT_00589f21 + _f.local_1a8 * 0x22) = (char)_f.local_dc;
        }
        else {
            _f.local_dc = *(unsigned char *)(DAT_00589f21 + _f.local_1a8 * 0x22);
        }
        FUN_0044cfd0();
        FUN_0044cea0();
        FUN_0044d030(GetDlgItem(DAT_0069c8c0, 0x3f5));
        return;
    case 2:
        _f.local_d0++;
        network_players = *(unsigned char *)(_f.local_d0);
        _f.local_d0++;
        memcpy((int)DAT_0069c930, _f.local_d0, 0xe);
        FUN_0044d030(GetDlgItem(DAT_0069c8b4, 0x3f5));
        sprintf((int)_f.local_cc, "dplay data: num=%d", network_players);
        FUN_00509b10((int)_f.local_cc);
        return;
    case 7:
        _f.local_d0++;
        _f.local_dc = *(unsigned char *)(_f.local_d0);
        _f.local_d0++;
        if (((&*(int *)network_player)[0] + 0) > _f.local_dc) {
            (*(int *)network_player)--;
            *(struct block_34 *)(DAT_00589f00 + *(int *)network_player * 0x22) = *(struct block_34 *)(DAT_00589f00 + (*(int *)network_player + 1) * 0x22);
        }
        memcpy((int)DAT_0069c930, _f.local_d0, 0xe);
        FUN_0044d030(GetDlgItem(DAT_0069c8b4, 0x3f5));
        return;
    case 3:
        _f.local_d0++;
        _f.local_dc = *(unsigned char *)(_f.local_d0);
        _f.local_d0++;
        *(int *)network_player = *(unsigned char *)(_f.local_d0);
        _f.local_d0++;
        sprintf((int)_f.local_cc, (int)DAT_0071eb24, network_players);
        FUN_00509b10((int)_f.local_cc);
        *(char *)(DAT_00589f21 + *(int *)network_player * 0x22) = (char)_f.local_dc;
        *(char *)(DAT_00589f20 + *(int *)network_player * 0x22) = DAT_0069c94c;
        *(int *)(DAT_00589f1c + *(int *)network_player * 0x22) = DAT_005487dc;
        *(char *)(DAT_00589f00 + *(int *)network_player * 0x22) = 0;
        sprintf((int)_f.local_cc, "index=%d\tid=%ld", *(int *)network_player, DAT_005487dc);
        FUN_00509b10((int)_f.local_cc);
        memcpy((int)DAT_0069c930, _f.local_d0, 0xe);
        _f.local_d0 += 0xe;
        *(int *)DAT_00589f1c = *(int *)(_f.local_d0);
        FUN_0050ab30();
        FUN_00509e50(0x7f00);
        _f.local_d8 = 6;
        _f.local_d7 = *(char *)network_player;
        _f.local_d6 = DAT_0069c94c;
        FUN_005397a0(0xfc, (int)&_f.local_d8, 3);
        FUN_0044d190();
        return;
    case 8:
        FUN_00509b10("DP_MSG_NET_MACHINE rcv'd");
        _f.local_d0++;
        network_players = *(unsigned char *)(_f.local_d0);
        _f.local_d0++;
        sprintf((int)_f.local_cc, (int)DAT_0071eb58, network_players);
        FUN_00509b10((int)_f.local_cc);
        _f.local_dc = *(unsigned char *)(_f.local_d0);
        _f.local_d0++;
        memcpy((int)DAT_00589f00, _f.local_d0, 0x88);
        PostMessageA(DAT_0069c8b4, 0x10, 0, 0);
        FUN_005050f0();
        DAT_005487d4 = 1;
        if (_f.local_dc == 2) {
            FUN_00507c60();
        }
        return;
    case 6:
        _f.local_d0++;
        _f.local_dc = *(unsigned char *)(_f.local_d0);
        _f.local_d0++;
        *(char *)(DAT_00589f20 + _f.local_dc * 0x22) = *(char *)(_f.local_d0);
        _f.local_d0++;
        FUN_00509b10("Diff rcv");
        return;
    default:
        _f.local_d0++;
        FUN_005072d0(_f.local_d0, _f.local_d0 + 0x12);
        return;
    }
}
