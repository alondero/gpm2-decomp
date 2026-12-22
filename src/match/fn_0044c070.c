// MATCH: exact
// Oracle function at virtual address 0x0044c070.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memset
#undef sprintf
#include "network.h"
#include "team.h"

extern int network_players;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern int app_instance;
extern int network_game;
extern char s__s____s_00717488[];
int log_link_text(LPARAM text);
int memset();
int sprintf();

void log_players(void)
{
    int text;

    unsigned int ww [50];
    int team;
    int mm;
    char lparam_2 [200];

    LoadStringA(app_instance, 0x3b93, &text_buffer, 0xff);
    text = (int)&text_buffer;
    log_link_text(text);
    for (team = 0; team < (&network_players)[0]; team = team + 1) {
        mm = 200;
        (*(int (__stdcall **)(int, int, unsigned int *, int *))(*(int *)network_game + 0x54))
            (network_game, link_players[team].connection, ww,
            &mm);
        sprintf(lparam_2, s__s____s_00717488, ww[2],
            &team_names + (unsigned int)teams[team].name * 0x14);
        log_link_text(lparam_2);
    }
    memset(lparam_2, 0x2d, 199);
    log_link_text(lparam_2);
}
