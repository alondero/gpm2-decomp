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
#include "supplier.h"
#include "transport.h"
#include "network.h"
#include "news.h"
#include "sponsor.h"
#include "mail.h"
#include "result.h"
#include "track.h"
#include "chassis.h"
#include "team.h"

extern int prefers_two_cars_page;
extern int network_players;
extern int network_mode;
extern char last_grand_prix;
extern char DAT_005b7980;
extern char DAT_005bb150;
extern char mail_count;
extern char car_incident;
extern char DAT_00661110;
extern char DAT_00662c80;
extern char DAT_0066d3c0;
extern char session_type;
extern char DAT_0066e540;
extern char shown_cars;
extern short two_cars_view_on;
extern char engine_capacity;
extern short season_tracks;
extern char team_names;
extern short race_index;
extern char season_number;
extern char DAT_006b2cd0;
extern char player_team;
extern char DAT_00716118;
extern char DAT_0071ac6c;
int set_engine_acceleration(void);
int memset();
int strcpy();

unsigned int FUN_004af9c0(HFILE file)
{
    unsigned char this_buffer [4];
    int team;
    short buffer [2];

    _lread(file, this_buffer, 2);
    _lread(file, buffer, 2);
    _lread(file, &DAT_00716118, 0x132);
    _lread(file, &engine_capacity, 0x60);
    _lread(file, &player_team, 2);
    _lread(file, &last_grand_prix, 0x14);
    _lread(file, &sponsors[0], 0x2a4);
    _lread(file, chassis[0], 0x17a0);
    _lread(file, tyre_suppliers[0].name, 0xb4);
    _lread(file, parts_suppliers[0].name, 0xb4);
    _lread(file, security_firms[0].name, 0xd8);
    _lread(file, &DAT_006b2cd0, 0x154);
    _lread(file, current_track.name, 0x94);
    _lread(file, tracks[0].name, 0xb90);
    _lread(file, session_track.name, 0x94);
    _lread(file, &race_index, 2);
    _lread(file, &season_number, 1);
    _lread(file, &mail_count, 0x1a);
    _lread(file, mail[0], 0x954c);
    _lread(file, &DAT_0071ac6c, 1);
    _lread(file, &DAT_005b7980, 0x69);
    _lread(file, fuel_suppliers[0].name, 0xb4);
    _lread(file, &race_results[0], 0x222);
    _lread(file, &DAT_0066d3c0, 6);
    _lread(file, transport_plans[0].wanted, 0xb6);
    _lread(file, latest_news.stories, 0x3662);
    _lread(file, race_news.stories, 0x3662);
    _lread(file, &DAT_005bb150, 0x3662);
    _lread(file, &DAT_0066e540, 0xa488);
    _lread(file, &DAT_00662c80, 0xa488);
    _lread(file, &shown_cars, 0x126);
    _lread(file, &car_incident, 0x27);
    _lread(file, &race_finishers[0], 0x30e);
    if (buffer[0] >= 3) {
        _lread(file, &DAT_00661110, 0x27);
    }
    else {
        memset(&DAT_00661110, 0, 0x27);
    }
    _lread(file, &session_type, 1);
    current_track = tracks[(short)(&season_tracks)[race_index]];
    prefers_two_cars_page = (int)two_cars_view_on;
    set_engine_acceleration();
    if (network_mode != 0) {
        for (team = 0; team < (&network_players)[0]; team = 1 + team) {
            strcpy(((char *)&link_players[team]) + 4,
                &team_names + (unsigned int)teams[team].name * 0x14);
        }
    }
    return 1;
}
