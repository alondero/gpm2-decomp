// MATCH: exact
// Oracle function at virtual address 0x00538f30.

extern int DAT_005487d0;
extern unsigned char DAT_005487d4;
extern int DAT_005487dc;
extern int network_player;
extern int network_players;
extern char link_players[];
extern char DAT_00589f1c[];
extern char DAT_00589f21[];
extern int DAT_0069c8b4;
extern int DAT_0069c8c0;
extern char DAT_0069c930[];
struct block_34 { char bytes[34]; };
extern int show_career_options_page();
extern int FUN_0044cd00();
extern int FUN_0044cea0();
extern int FUN_0044d030();
extern int FUN_00538510();
extern int FUN_00538730();
extern int FUN_005397a0();
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
extern int memcpy();

void FUN_00538f30(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_ec;
        char local_e8;
        char local_e7;
        char local_e6[14];
        int local_d8;
        char local_d4;
        char pad_1[203];
        int local_8;
        char pad_2[4];
    } _f;
#pragma pack(pop)

    switch ((unsigned int)*(int *)(param_1)) {
    case 0x103:
        break;
    case 3:
        _f.local_8 = param_1;
        if (network_player == 0) {
            if (network_players < 4 && DAT_005487d4 == 0) {
                DAT_005487d0 = 0;
                FUN_0044cd00(_f.local_8);
            }
            else {
                _f.local_d4 = 9;
                DAT_005487d0 = 1;
                FUN_00538510(DAT_005487dc, *(int *)(_f.local_8 + 8), 1, (int)&_f.local_d4, 3);
            }
        }
        return;
    case 5:
    case 0x31:
    case 0x101:
        if (DAT_005487d0 != 0) {
            DAT_005487d0 = 0;
        }
        else {
            if (DAT_005487d4 != 0 || *(int *)(param_1) != 5) {
                if (network_player != 0 && *(int *)(param_1) == 5) {
                }
                else {
                    FUN_00538730();
                    show_career_options_page();
                }
            }
            else {
                if (network_player == 0) {
                    _f.local_d8 = param_1;
                    for (_f.local_ec = 0; ((&network_players)[0] + 0) > _f.local_ec; _f.local_ec++) {
                        if (*(int *)(DAT_00589f1c + _f.local_ec * 0x22) == *(int *)(_f.local_d8 + 8)) {
                            *(char *)(DAT_0069c930 + *(unsigned char *)(DAT_00589f21 + _f.local_ec * 0x22)) = 0x64;
                            _f.local_e8 = 7;
                            _f.local_e7 = (char)_f.local_ec;
                            memcpy((int)_f.local_e6, (int)DAT_0069c930, 0xe);
                            FUN_005397a0(0xfb, (int)&_f.local_e8, 0x10);
                            network_players--;
                            for (; (network_players - 1 + 0) > _f.local_ec; _f.local_ec++) {
                                *(struct block_34 *)(link_players + _f.local_ec * 0x22) = *(struct block_34 *)(link_players + (_f.local_ec + 1) * 0x22);
                            }
                            FUN_0044cea0();
                            FUN_0044d030(GetDlgItem(DAT_0069c8c0, 0x3f5));
                            break;
                        }
                    }
                }
                else {
                    PostMessageA(DAT_0069c8b4, 0x10, 0, 0);
                }
            }
        }
        return;
    case 6:
        ;
    }
}
