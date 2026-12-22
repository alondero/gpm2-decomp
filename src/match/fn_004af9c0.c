// MATCH: exact
// Oracle function at virtual address 0x004af9c0.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define memset memset_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memcpy
#undef memset
#undef strcpy
#include "mail.h"
#include "result.h"
#include "track.h"
#include "chassis.h"
#include "team.h"

extern int DAT_0054df34;
extern int network_players;
extern int network_mode;
extern char link_players;
extern char DAT_005b0af0;
extern char latest_news;
extern char DAT_005b7980;
extern char race_news;
extern char DAT_005bb150;
extern char mail_count;
extern char car_incident;
extern char DAT_006514e0;
extern char DAT_00661110;
extern char DAT_00662c80;
extern char DAT_0066d3c0;
extern char session_type;
extern char DAT_0066e540;
extern char DAT_0067d9d0;
extern short two_cars_view_on;
extern char DAT_0069ced0;
extern short season_tracks;
extern char team_names;
extern short race_index;
extern char season_number;
extern char DAT_006b2cd0;
extern char DAT_006b2e30;
extern char DAT_006be750;
extern char DAT_006bec10;
extern char player_team;
extern char DAT_006dfa30;
extern char DAT_006e8b10;
extern char DAT_00716118;
extern char DAT_0071ac6c;
int FUN_00430c60(void);
int memset();
int strcpy();

unsigned int FUN_004af9c0(HFILE param_1)
{
    unsigned char local_10 [4];
    int local_c;
    short local_8 [2];

    _lread(param_1, local_10, 2);
    _lread(param_1, local_8, 2);
    _lread(param_1, &DAT_00716118, 0x132);
    _lread(param_1, &DAT_0069ced0, 0x60);
    _lread(param_1, &player_team, 2);
    _lread(param_1, &DAT_005b0af0, 0x14);
    _lread(param_1, &DAT_006b2e30, 0x2a4);
    _lread(param_1, chassis[0], 0x17a0);
    _lread(param_1, &DAT_006bec10, 0xb4);
    _lread(param_1, &DAT_006be750, 0xb4);
    _lread(param_1, &DAT_006dfa30, 0xd8);
    _lread(param_1, &DAT_006b2cd0, 0x154);
    _lread(param_1, current_track.name, 0x94);
    _lread(param_1, tracks[0].name, 0xb90);
    _lread(param_1, session_track.name, 0x94);
    _lread(param_1, &race_index, 2);
    _lread(param_1, &season_number, 1);
    _lread(param_1, &mail_count, 0x1a);
    _lread(param_1, mail[0], 0x954c);
    _lread(param_1, &DAT_0071ac6c, 1);
    _lread(param_1, &DAT_005b7980, 0x69);
    _lread(param_1, &DAT_006e8b10, 0xb4);
    _lread(param_1, &race_results[0], 0x222);
    _lread(param_1, &DAT_0066d3c0, 6);
    _lread(param_1, &DAT_006514e0, 0xb6);
    _lread(param_1, &latest_news, 0x3662);
    _lread(param_1, &race_news, 0x3662);
    _lread(param_1, &DAT_005bb150, 0x3662);
    _lread(param_1, &DAT_0066e540, 0xa488);
    _lread(param_1, &DAT_00662c80, 0xa488);
    _lread(param_1, &DAT_0067d9d0, 0x126);
    _lread(param_1, &car_incident, 0x27);
    _lread(param_1, &race_finishers[0], 0x30e);
    if (local_8[0] >= 3) {
        _lread(param_1, &DAT_00661110, 0x27);
    }
    else {
        memset(&DAT_00661110, 0, 0x27);
    }
    _lread(param_1, &session_type, 1);
    current_track = tracks[(short)(&season_tracks)[race_index]];
    DAT_0054df34 = (int)two_cars_view_on;
    FUN_00430c60();
    if (network_mode != 0) {
        for (local_c = 0; local_c < (&network_players)[0]; local_c = 1 + local_c) {
            strcpy((&link_players + local_c * 0x22) + 4,
                &team_names + (unsigned int)teams[local_c].name * 0x14);
        }
    }
    return 1;
}
