// MATCH: exact
// Oracle function at virtual address 0x004a4c90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma pack(push, 1)
typedef struct { unsigned char b[148]; } _copy_148;
#pragma pack(pop)
extern unsigned int network_player;
extern int network_players;
extern int network_mode;
extern unsigned char DAT_0066d1b4;
extern unsigned char session_type;
extern unsigned short DAT_0066e508;
extern int DAT_0069c994;
extern unsigned short DAT_0069cf0e;
extern short race_index;
extern unsigned char DAT_006ac440;
extern unsigned char DAT_006b4756;
extern unsigned char DAT_006b65f0;
extern unsigned short player_team;
extern unsigned int main_window;
extern int active_control;
int FUN_0040b0a0(void);
int FUN_00448530(void);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00472f60(int param_1, int param_2);
int FUN_004a4ed0(void);
int FUN_004de950(void);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_00532960(int param_1, int param_2, int param_3, int param_4, int param_5);

void FUN_004a4c90(void)
{
    int jj;
    unsigned int mm [8];
    int pp;

    pp = 0;
    switch (active_control) {
    case 0:
        break;
    case 1:
        if (DAT_0069c994 == 1) {
            session_type = 0;
            if (network_mode != 0) {
                player_team = (unsigned short)network_player;
            }
            FUN_00448530();
            FUN_0040b0a0();
        }
        else if (DAT_0069c994 == 2) {
            *(_copy_148 *)(&DAT_006ac440) = *(_copy_148 *)((unsigned int *)(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[race_index] * 0x94));
            FUN_004de950();
        }
        else {
            if (network_mode != 0) {
                if (network_player == 0) {
                    FUN_00532960(1, 0, 0x6c, DAT_006b4756, session_type);
                }
                else if ((network_mode == 2) && (network_player != 0)) {
                    SetTimer(main_window, 0x1e, 4000, (TIMERPROC)0x0);
                }
            }
            FUN_004a4ed0();
            session_type = 1;
        }
        break;
    case 2:
        FUN_00448530();
        FUN_0040b0a0();
        break;
    default:
        pp = active_control - 3;
        DAT_006b4756 = DAT_006b4756 ^ (1 << pp);
        FUN_00472f60(active_control, 2);
        FUN_0044eb90(active_control, 0);
        if (((network_mode != 0) && (network_player == 0)) && ((DAT_0066e508 & 8) == 0)) {
            mm[0] = 0;
            mm[1] = 0x72;
            mm[2] = (unsigned int)DAT_006b4756;
            mm[3] = (unsigned int)session_type;
            for (jj = 1; jj < (network_players + 0); jj = jj + 1) {
                if ((&DAT_0066d1b4)[jj] != 0) {
                    send_packet(0x33, 0, jj, 0, mm, 0x20);
                }
            }
        }
        break;
    }
}
