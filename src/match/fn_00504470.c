// MATCH: exact
// Oracle function at virtual address 0x00504470.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define sprintf sprintf_hidden
#define strcmp strcmp_hidden
#include <windows.h>
#undef memcpy
#undef sprintf
#undef strcmp
#include "team.h"

extern unsigned char DAT_005498d8;
extern unsigned char DAT_0054cb58;
extern unsigned char DAT_0054ccb0;
extern unsigned char DAT_0054ccc4;
extern unsigned char DAT_0054ccf2;
extern unsigned char DAT_0054ccf4;
extern unsigned int DAT_0054e6c0;
extern unsigned int network_player;
extern unsigned int network_players;
extern unsigned int network_mode;
extern unsigned char link_players;
extern unsigned char DAT_00589f02;
extern unsigned int DAT_00589fa8;
extern unsigned char DAT_00589fd8;
extern unsigned char DAT_0069c94c;
extern unsigned char team_names;
extern unsigned char game_folder;
extern unsigned char DAT_0071b928;
extern unsigned int DAT_0071c8c4;
extern unsigned int DAT_0071c8cc;
extern unsigned int _DAT_00589fd4;
extern char s__s_SaveGame_Net_0071b92c[];
int FUN_0043c3a0(void);
int FUN_00444910(void);
int save_or_load(int mode, char *name);
int send_file(unsigned int param_1, LPCSTR name, unsigned char param_3);
int show_waiting_notice(void);
int FUN_005354c0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int memcpy();
int sprintf();
int strcmp();

void FUN_00504470(int param_1)
{
#pragma pack(push, 1)
    struct frame {
        int i;
        unsigned int j;
        unsigned char local_4[2];
        unsigned int local_1ae;
        unsigned int local_1aa;
        unsigned int local_1a6;
        unsigned int local_1a2;
        unsigned char local_19e_pad[2];
        unsigned char local_19c;
        unsigned char buffer [199];
        int local_d4;
        int team;
        char name [200];
    } f;
#pragma pack(pop)

    f.j = 0;
    network_mode = 2;
    DAT_0054e6c0 = 2;
    if (DAT_0071c8c4 != 0) {
        DAT_0054cb58 = 0;
        DAT_005498d8 = DAT_0054cb58;
        f.local_d4 = DAT_0071c8cc + 1;
        network_players = f.local_d4;
        network_player = 0;
        for (f.team = 0; f.team < 0xe; f.team = f.team + 1) {
            teams[f.team].control = 0;
        }
        for (f.j = 0; (int)f.j < f.local_d4 + 0; f.j = f.j + 1) {
            f.team = 0;
            goto player_scan_test;
        player_scan_increment:
            f.team = f.team + 1;
        player_scan_test:
            if (f.team < 0xd) {
                if (strcmp(&team_names + (unsigned int)teams[f.team].name * 0x14,
                    &DAT_0054ccb0 + f.j * 0x46 + 0x18) == 0) {
                }
                else {
                    goto player_scan_increment;
                }
            }
        player_scan_done:
            ;
            *(short *)(&DAT_00589f02 + f.j * 0x22) = (short)f.j;
            (&link_players)[f.j * 0x22] = 0;
            teams[f.team].control = 1;
            if (f.j == 0) {
                teams[f.team].difficulty = DAT_0069c94c;
            }
            else {
                teams[f.team].difficulty = (&DAT_0054ccf2)[f.j * 0x46];
            }
            FUN_00444910();
        }
        for (f.i = 1; f.i < 4; f.i = f.i + 1) {
            if (*(int *)((int)&DAT_0054ccc4 + f.i * 0x46) != 0) {
                teams[*(short *)(&DAT_0054ccf4 + f.i * 0x46)].difficulty =
                    (&DAT_0054ccf2)[f.i * 0x46];
            }
        }
        teams[13].control = 2;
        teams[12].control = 2;
        teams[11].control = 2;
        link_players = 1;
        f.j = 1;
        goto send_test;
    send_increment:
        f.j = f.j + 1;
    send_test:
        if ((f.local_d4 + 0) > (int)f.j) {
            f.local_4[0] = 0x1f;
            f.local_4[1] = 0;
            f.local_1ae = 0x16;
            f.local_1aa = 0;
            f.local_1a6 = 0;
            f.local_1a2 = f.local_d4 << 8 | f.j;
            f.local_19c = (unsigned char)f.j;
            memcpy(f.buffer, &f.local_4[0], 0x12);
            FUN_005354c0(f.j, &f.local_19c, 0x13);
            goto send_increment;
        }
    send_done:
        ;
        FUN_0043c3a0();
        if (param_1 == 2) {
            save_or_load(8, &DAT_0071b928);
        }
        DAT_00589fa8 = 1;
        DAT_00589fd8 = 0;
        _DAT_00589fd4 = 1;
        sprintf(f.name, s__s_SaveGame_Net_0071b92c, &game_folder);
        save_or_load(1, f.name);
        send_file(0xfb, f.name, 0x62);
        show_waiting_notice();
        DAT_00589fa8 = 0;
    }
}
