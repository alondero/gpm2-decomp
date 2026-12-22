// MATCH: exact
// Oracle function at virtual address 0x004118c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char network_player;
extern int network_players;
extern int network_mode;
extern unsigned char menus_are_on;
extern int link_timer_procedure;
extern int link_timer;
int exit_after_leaving(void);
int restart_after_leaving(void);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
HCURSOR set_cursor(LPCSTR cursor_id);
int hold_input(void);

void leave_link_game(int is_leaving_program)
{
    unsigned char local_4[2];

    if ((network_mode == 2) && (network_players >= 2)) {
        local_4[0] = (unsigned char)network_player;
        local_4[1] = (unsigned char)is_leaving_program;
        send_packet(0x83, 0, 0xfc, 0, &local_4[0], 2);
    }
    else {
        send_packet(0x13, 0, 0xfe, 0, &menus_are_on, 1);
    }
    set_cursor(0x7f02);
    hold_input();
    if (is_leaving_program != 0) {
        link_timer_procedure = exit_after_leaving;
    }
    else {
        link_timer_procedure = restart_after_leaving;
    }
    link_timer = SetTimer((HWND)0x0, 0, 6000, link_timer_procedure);
}
