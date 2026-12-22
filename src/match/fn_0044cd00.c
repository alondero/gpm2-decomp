// MATCH: exact
// Oracle function at virtual address 0x0044cd00.

extern int network_player;
extern char network_players[];
extern char DAT_00589f00[];
extern char DAT_00589f1c[];
extern char DAT_00589f21[];
extern int DAT_0069c8c0;
extern char DAT_0069c930[];
extern int FUN_0044cea0();
extern int FUN_0044cfd0();
extern int FUN_0044d030();
extern int FUN_00509b10();
extern int FUN_00538510();
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
extern int memcpy();
extern int sprintf();
extern int strcpy();

int FUN_0044cd00(int param_1)
{
#pragma pack(push, 1)
    struct {
        char local_e8[200];
        int local_20;
        int local_1c;
        char local_18[24];
    } _f;
#pragma pack(pop)

    for (_f.local_20 = 0; _f.local_20 < 0xe; _f.local_20++) {
        if (*(unsigned char *)(DAT_0069c930 + _f.local_20) >= 0x64) {
            *(char *)(DAT_0069c930 + _f.local_20) = *(char *)network_players;
            break;
        }
    }
    _f.local_1c = (int)_f.local_18;
    *(char *)(_f.local_1c) = 3;
    _f.local_1c++;
    *(char *)(_f.local_1c) = (char)_f.local_20;
    _f.local_1c++;
    *(char *)(_f.local_1c) = *(char *)network_players;
    _f.local_1c++;
    memcpy(_f.local_1c, (int)DAT_0069c930, 0xe);
    _f.local_1c += 0xe;
    *(int *)(_f.local_1c) = *(int *)(DAT_00589f1c + network_player * 0x22);
    _f.local_1c += 4;
    FUN_0044d030(GetDlgItem(DAT_0069c8c0, 0x3f5));
    sprintf((int)_f.local_e8, "sending DP_MSG_INITIAL_TEAM to %d", *(int *)network_players);
    FUN_00509b10((int)_f.local_e8);
    FUN_00538510(*(int *)(DAT_00589f1c + network_player * 0x22), *(int *)(param_1 + 8), 1, (int)_f.local_18, 0x16);
    *(char *)(DAT_00589f21 + *(int *)network_players * 0x22) = (char)_f.local_20;
    *(int *)(DAT_00589f1c + *(int *)network_players * 0x22) = *(int *)(param_1 + 8);
    strcpy((int)(DAT_00589f00 + *(int *)network_players * 0x22 + 4), *(int *)(param_1 + 0x20));
    (*(int *)network_players)++;
    FUN_0044cfd0();
    FUN_0044cea0();
    return 1;
}
