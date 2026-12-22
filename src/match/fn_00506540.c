// MATCH: exact
// Oracle function at virtual address 0x00506540.

#include "network.h"

extern int chat_edit_box;
extern int network_player[];
extern int network_players[];
extern int chat_to_back_after_sending;
extern int chat_ping_after_sending;
extern unsigned char chat_targets;
int sprintf();
int strlen();
int strcat();
void send_packet();
void activate_window();
__declspec(dllimport) int __stdcall SendMessageA(int handle, int message, int wparam, int lparam);
__declspec(dllimport) int __stdcall MessageBeep(int type);

void send_chat_line(void)
{
    int target;
    char buf_2[200];
    char this_temp[200];
    int the_len;

    sprintf(buf_2, "%s: ", link_players[network_player[0]].name);
    the_len = strlen(buf_2);
    *(short *)this_temp = 0xc7;
    the_len += SendMessageA(chat_edit_box, 0xc4, 0, (int)this_temp);
    strcat(buf_2, this_temp);
    buf_2[the_len] = 0;
    for (target = 0; !(target >= network_players[0]); target++) {
        if (target == network_player[0] || ((1 << target) & chat_targets) != 0) {
            send_packet(0, 1, target, 0, (int)buf_2);
        }
    }
    if (chat_ping_after_sending != 0) {
        MessageBeep(0);
    }
    if (chat_to_back_after_sending != 0) {
        activate_window(0);
    }
}
