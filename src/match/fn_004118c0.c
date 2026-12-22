// MATCH: exact
// Oracle function at virtual address 0x004118c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char network_player;
extern int network_players;
extern int network_mode;
extern unsigned char DAT_006dc700;
extern int DAT_007153f4;
extern int DAT_007153f8;
int FUN_00411980(void);
int FUN_004119b0(void);
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
HCURSOR set_cursor(LPCSTR cursor_id);
int FUN_0050ab10(void);

void FUN_004118c0(int param_1)
{
    unsigned char local_4[2];

    if ((network_mode == 2) && (network_players >= 2)) {
        local_4[0] = (unsigned char)network_player;
        local_4[1] = (unsigned char)param_1;
        send_packet(0x83, 0, 0xfc, 0, &local_4[0], 2);
    }
    else {
        send_packet(0x13, 0, 0xfe, 0, &DAT_006dc700, 1);
    }
    set_cursor(0x7f02);
    FUN_0050ab10();
    if (param_1 != 0) {
        DAT_007153f4 = FUN_00411980;
    }
    else {
        DAT_007153f4 = FUN_004119b0;
    }
    DAT_007153f8 = SetTimer((HWND)0x0, 0, 6000, DAT_007153f4);
}
