// MATCH: exact
// Oracle function at virtual address 0x0044c620.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"
#include "network.h"
#include "team.h"

extern unsigned int network_player;
extern unsigned int page_choice_1;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int start_network_transfer(unsigned int target, unsigned int flags, unsigned int *header, int mode);
int close_notice(void);
int strcpy();

void team_choice_answered(int param_1)
{
    int mode_2;
    int *this_entry;
    int packet_4[6];
    int this_available;
    int the_row;

    the_row = 0;
    this_available = 1;
    mode_2 = *(int *)(param_1 + 0x10);
    this_entry = (int *)(param_1 + 0x20);
    for (; the_row < 4; the_row = the_row + 1) {
        if (this_entry[5] != 0) {
            switch (mode_2) {
            case 2:
                if (*this_entry != 0) {
                    this_available = 0;
                }
                break;
            }
        }
        this_entry = this_entry + 6;
    }
    switch (mode_2) {
    case 2:
        if (this_available == 0) {
            close_notice();
            show_message(main_window, load_text(0x3aa0), load_title(0x3a9f), 0);
        }
        else {
            packet_4[4] = 3;
            packet_4[0] = page_choice_1;
            packet_4[1] = network_player;
            strcpy(link_players[network_player].name,
                &team_names + (unsigned int)teams[page_choice_1].name * 0x14);
            start_network_transfer(0xfc, 0, packet_4, 0);
        }
        break;
    }
}
