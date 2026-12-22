// MATCH: exact
// Oracle function at virtual address 0x004b07f0.

#include "car.h"

extern char race_screen[];
extern char DAT_0061b26c[];
extern char DAT_0061b26e[];
extern char DAT_00638800[];
extern char DAT_00638810[];
extern char cars_off_track[];
extern char DAT_00638a33[];
extern char DAT_00638a40[];
extern char driver_message_first[];
extern char pole_driver[];
extern char grid_slots[];
extern char race_team[];
extern char focus_car[];
extern char page_context[];
extern char DAT_00645dac[];
extern char driver_message_shown[];
extern char car_ahead[];
extern char roll_length[];
extern char car_has_stalled[];
extern char DAT_00645e10[];
extern char driver_messages[];
extern char leader_lap[];
extern char DAT_00645fc8[];
extern char weather_now[];
extern char race_message_texts[];
extern char lap_positions[];
extern char car_was_stepped[];
extern char DAT_00647457[];
extern char running_seat[];
extern char first_finisher[];
extern char car_incident[];
extern char tv_report[];
extern char DAT_006510d1[];
extern char running_team[];
extern char zone_colours[];
extern char DAT_00651240[];
extern char DAT_00651250[];
extern char session_over_ticks[];
extern char car_speeds_shown[];
extern char DAT_006514d0[];
extern char DAT_006514e0[];
extern char ticks_between_cars[];
extern char pit_is_busy[];
extern char DAT_006515b0[];
extern char ticks_to_next_car[];
extern char teams_to_run[];
extern char DAT_00651b20[];
extern char DAT_00651b50[];
extern char pit_board_minutes[];
extern char scrutineer_picture_shown[];
extern char race_speed[];
extern char grid_is_set[];
extern char track_step_length[];
extern char first_running_team[];
extern char start_line_width[];
extern char teams_to_run_count[];
extern char car_order[];
extern char cars_finished[];
extern char test_track[];
extern char laps_to_run[];
extern char weather_steps[];
extern char DAT_0066d261[];
extern char grid_from_file[];
extern char helicopter_view_on[];
extern char teams_run[];
extern char car_setup_kept[];
extern char car_count[];
extern char pit_board_seconds[];
extern char DAT_0066d3b0[];
extern char picking_car_on_track[];
extern char target_weather[];
extern char race_ticks[];
extern char DAT_0066d3c0[];
extern char default_car_data[];
extern char weather_interval[];
extern char pit_board_fraction[];
extern char fastest_lap_hundredths[];
extern char DAT_0066dc10[];
extern char DAT_0066dc40[];
extern char DAT_0066de70[];
extern char DAT_0066e507[];
extern char race_flags[];
extern char driver_message_next[];
extern int allocated_cars;
extern char DAT_006789d0[];
extern char cars_on_track[];
extern char race_step_count[];
extern char DAT_0067d840[];
extern char grid_page_was_shown[];
extern char DAT_0067db00[];
extern char race_page_open[];
extern char session_started[];
extern char race_seat[];
extern char time_per_point[];
extern char race_message_shown[];
extern char last_driver_message[];
extern char DAT_00680f90[];
extern char DAT_006907e0[];
extern char DAT_0069cbb0[];
extern char fastest_pit_times[];
extern char DAT_006b1ca0[];
extern char DAT_006b3380[];
extern char DAT_00718768[];
extern char DAT_0071876c[];
extern char track_number[];
__declspec(dllimport) int __stdcall _lwrite(int, int, int);
extern int _msize();

int write_race_state(int file)
{
    int the_buffer;
    short buffer_2;

    buffer_2 = 1;
    if (_lwrite(file, (int)&buffer_2, 2) == -1) {
        return 0;
    }
    buffer_2 = 0;
    if (_lwrite(file, (int)&buffer_2, 2) == -1) {
        return 0;
    }
    *(short *)&the_buffer = _msize(allocated_cars);
    if (_lwrite(file, (int)&the_buffer, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)&cars[0], the_buffer & 0xffff) == -1) {
        return 0;
    }
    *(short *)&the_buffer = 0x55c;
    if (_lwrite(file, (int)&the_buffer, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006515b0, the_buffer & 0xffff) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006907e0, 0x1f8) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00680f90, 0x1f8) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)first_finisher, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)target_weather, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)grid_is_set, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00651240, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)focus_car, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_seat, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_team, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)track_number, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)start_line_width, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)zone_colours, 0x12c) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0066dc40, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00651250, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00638810, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)lap_positions, 0xdb6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0066dc10, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_incident, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_has_stalled, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)leader_lap, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)time_per_point, 4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_flags, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_order, 0x4e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)grid_is_set, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00638a40, 0x138) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00651b50, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_page_open, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)roll_length, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)grid_page_was_shown, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_setup_kept, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00718768, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0071876c, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)session_over_ticks, 4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)helicopter_view_on, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)first_finisher, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)cars_finished, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)cars_off_track, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006514e0, 0xb6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)time_per_point, 4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)track_step_length, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_message_texts, 0x5e6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_message_shown, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_was_stepped, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)picking_car_on_track, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_ahead, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)pit_is_busy, 0x10) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)pit_board_minutes, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)pit_board_seconds, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)pit_board_fraction, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)session_started, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)fastest_lap_hundredths, 4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0061b26c, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006510d1, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00638a33, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0066d261, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)scrutineer_picture_shown, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)grid_slots, 0x140) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)zone_colours, 0x12c) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00651240, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)lap_positions, 0xdb6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)default_car_data, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)grid_from_file, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_speeds_shown, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)test_track, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)weather_interval, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00647457, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)weather_steps, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_step_count, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)weather_now, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_ticks, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)target_weather, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)tv_report, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0066de70, 0x28) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0066d3c0, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)cars_on_track, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0066e507, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)ticks_between_cars, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)ticks_to_next_car, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)running_team, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)running_seat, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)first_running_team, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)teams_run, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)teams_to_run_count, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_speed, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_count, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)teams_to_run, 0xe) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0069cbb0, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006b1ca0, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006b3380, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)fastest_pit_times, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0067d840, 0x186) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_messages, 0x186) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006789d0, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_message_shown, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00645e10, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_message_first, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00651b20, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_message_next, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0067db00, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)last_driver_message, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)laps_to_run, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)page_context, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_006514d0, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00645dac, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0066d3b0, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00638800, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_00645fc8, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_flags, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)start_line_width, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)focus_car, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_team, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_seat, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)pole_driver, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)DAT_0061b26e, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_screen, 2) == -1) {
        return 0;
    }
    return 1;
}
