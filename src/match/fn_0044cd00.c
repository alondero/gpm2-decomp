// MATCH: exact
// Oracle function at virtual address 0x0044cd00.

extern int network_player;
extern char network_players[];
extern char link_players[];
extern char DAT_00589f1c[];
extern char DAT_00589f21[];
extern int DAT_0069c8c0;
extern char DAT_0069c930[];
extern int FUN_0044cea0();
extern int FUN_0044cfd0();
extern int FUN_0044d030();
extern int no_action();
extern int FUN_00538510();
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
extern int memcpy();
extern int sprintf();
extern int strcpy();

int FUN_0044cd00(int param_1)
{
#pragma pack(push, 1)
    struct {
        char text[200];
        int i;
        int buffer;
        char local_18[24];
    } _f;
#pragma pack(pop)

    for (_f.i = 0; _f.i < 0xe; _f.i++) {
        if (*(unsigned char *)(DAT_0069c930 + _f.i) >= 0x64) {
            *(char *)(DAT_0069c930 + _f.i) = *(char *)network_players;
            break;
        }
    }
    _f.buffer = (int)_f.local_18;
    *(char *)(_f.buffer) = 3;
    _f.buffer++;
    *(char *)(_f.buffer) = (char)_f.i;
    _f.buffer++;
    *(char *)(_f.buffer) = *(char *)network_players;
    _f.buffer++;
    memcpy(_f.buffer, (int)DAT_0069c930, 0xe);
    _f.buffer += 0xe;
    *(int *)(_f.buffer) = *(int *)(DAT_00589f1c + network_player * 0x22);
    _f.buffer += 4;
    FUN_0044d030(GetDlgItem(DAT_0069c8c0, 0x3f5));
    sprintf((int)_f.text, "sending DP_MSG_INITIAL_TEAM to %d", *(int *)network_players);
    no_action((int)_f.text);
    FUN_00538510(*(int *)(DAT_00589f1c + network_player * 0x22), *(int *)(param_1 + 8), 1, (int)_f.local_18, 0x16);
    *(char *)(DAT_00589f21 + *(int *)network_players * 0x22) = (char)_f.i;
    *(int *)(DAT_00589f1c + *(int *)network_players * 0x22) = *(int *)(param_1 + 8);
    strcpy((int)(link_players + *(int *)network_players * 0x22 + 4), *(int *)(param_1 + 0x20));
    (*(int *)network_players)++;
    FUN_0044cfd0();
    FUN_0044cea0();
    return 1;
}
