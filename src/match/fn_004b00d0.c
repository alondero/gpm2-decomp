// MATCH: exact
// Oracle function at virtual address 0x004b00d0.

extern char last_grand_prix[];
extern char latest_news[];
extern char news_page_stories[];
extern char race_news[];
extern char spare_news[];
extern char DAT_005beb90[];
extern char mail_count[];
extern char car_incident[];
extern char DAT_006514e0[];
extern char driver_incidents[];
extern char DAT_00662c80[];
extern char DAT_0066d110[];
extern char tv_coverage_teams[];
extern char session_type[];
extern char DAT_0066dc40[];
extern char DAT_0066e540[];
extern char shown_cars[];
extern char DAT_0069cbb0[];
extern char engine_capacity[];
extern char race_index[];
extern char DAT_006ac440[];
extern char season_number[];
extern char numbered_part_names[];
extern char DAT_006b2e30[];
extern char DAT_006b4780[];
extern char DAT_006b65f0[];
extern char DAT_006be750[];
extern char DAT_006bec10[];
extern char player_team[];
extern char DAT_006dfa30[];
extern char DAT_006e8b10[];
extern char game_settings[];
extern char shown_news_count[];
__declspec(dllimport) int __stdcall _lwrite(int, int, int);

int write_game_data(int file)
{
    short the_buffer;

    the_buffer = 1;
    if (_lwrite(file, (int)&the_buffer, 2) == -1) {
        return 0;
    }
    the_buffer = 3;
    if (_lwrite(file, (int)&the_buffer, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)game_settings, 0x132) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)engine_capacity, 0x60) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)player_team, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)last_grand_prix, 0x14) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006b2e30, 0x2a4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006b4780, 0x17a0) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006bec10, 0xb4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006be750, 0xb4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006dfa30, 0xd8) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)numbered_part_names, 0x154) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006ac440, 0x94) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006b65f0, 0xb90) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0066d110, 0x94) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_index, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)season_number, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)mail_count, 0x1a) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_005beb90, 0x954c) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)shown_news_count, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)news_page_stories, 0x69) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006e8b10, 0xb4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0066dc40, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)tv_coverage_teams, 6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006514e0, 0xb6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)latest_news, 0x3662) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_news, 0x3662) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)spare_news, 0x3662) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0066e540, 0xa488) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00662c80, 0xa488) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)shown_cars, 0x126) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_incident, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0069cbb0, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_incidents, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)session_type, 1) == -1) {
        return 0;
    }
}
