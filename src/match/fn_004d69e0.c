// MATCH: exact
// Oracle function at virtual address 0x004d69e0.

#include "popup.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int network_players;
extern int tag_player_it;
extern int page_draw;
int show_page(unsigned int flags);
int show_tag_page(void);
int draw_tag_page(void);
int restore_tag_player(int player, int redraw);
int draw_tag_player(int player, unsigned char flags);
int close_tag_page(void);
int move_tag_player(int player, unsigned int key);
int pass_tag(void);
int memcpy();

void receive_tag_packet(int *buffer)
{
    int value;

    if (*buffer == 1) {
        buffer = buffer + 1;
        value = *buffer;
        buffer = buffer + 1;
        restore_tag_player(value, 1);
        tag_players[value].x = *buffer;
        buffer = buffer + 1;
        tag_players[value].y = *buffer;
        buffer = buffer + 1;
        for (value = 0; network_players > value; value = value + 1) {
            draw_tag_player(value, 1);
        }
        pass_tag();
    }
    else if (*buffer == 2) {
        buffer = buffer + 1;
        tag_player_it = *buffer;
        buffer = buffer + 1;
        memcpy(&tag_players[0], buffer, 0x30);
        if (page_draw == draw_tag_page) {
            show_page(0);
        }
        else {
            show_tag_page();
        }
    }
    else if (*buffer == 3) {
        buffer = buffer + 1;
        value = *buffer;
        buffer = buffer + 1;
        move_tag_player(value, *buffer);
    }
    else if (*buffer == 4) {
        close_tag_page();
    }
}
