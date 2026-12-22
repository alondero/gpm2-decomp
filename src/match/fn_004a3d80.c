// MATCH: exact
// Oracle function at virtual address 0x004a3d80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned int going_to_race;
extern unsigned int go_to_race_timer_number;
extern unsigned int page_choice_1;
int go_to_race_timer(void);
int show_race_announcement_page(void);
int finish_network_transfer();
int start_network_transfer(unsigned int target, unsigned int flags, unsigned int *header, int mode);
int wait_for_other_players(void);

void go_to_race(void)
{
    int unused;
    int the_timeout;
    unsigned char this_packet[16];

    if ((network_mode != 0) && (network_player != 0) && (page_choice_1 == 0)) {
        going_to_race = (void *)go_to_race_timer;
        go_to_race_timer_number = SetTimer((HWND)0, 0, 5000, going_to_race);
        wait_for_other_players();
        the_timeout = 0x32;
        start_network_transfer(0xfc, 0, this_packet, (void *)finish_network_transfer);
    }
    else {
        show_race_announcement_page();
    }
}
