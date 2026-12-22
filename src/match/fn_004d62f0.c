// MATCH: exact
// Oracle function at virtual address 0x004d62f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int network_players;
int restore_screen(void);
int draw_tag_names(void);
int draw_tag_player(int player, unsigned char flags);

void draw_tag_page(void)
{
    int i;

    restore_screen();
    for (i = 0; i < network_players; i = i + 1) {
        draw_tag_player(i, 0);
    }
    draw_tag_names(0);
}
