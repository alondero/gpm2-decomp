// MATCH: exact
// Oracle function at virtual address 0x0051bbe0.

extern int active_control;
extern int network_mode;
extern int DAT_0054dfbc;
extern int race_list_owner;
extern int network_player;
extern char player_team[];
extern int scratch_buffer;
extern short page_context;
extern short two_cars_view_on;
extern signed char session_started;
extern unsigned char DAT_00645fd0;
void send_packet();
void stop_page_timer();
void load_file();
void send_link_lobby_packet();
void FUN_00518c50();
void open_two_cars_page();
void open_race_page();
void resume_race_clock();
void FUN_005117d0();
void FUN_00487f10();
void FUN_00513270();
int FUN_0051bd00();
void show_pit_stops();

void live_results_page_action(void)
{
    if (active_control != 0) {
        if (network_mode != 0 && DAT_0054dfbc != 0xc && network_player == race_list_owner) {
            send_packet(0x64, 0, 0xfe, 0, player_team, 1);
        }
        stop_page_timer();
        load_file("tinycars.edy", scratch_buffer, 0x5a68);
        if (page_context == 1) {
            send_link_lobby_packet();
            if (two_cars_view_on != 0) {
                FUN_00518c50();
                open_two_cars_page();
            } else {
                open_race_page();
                if (session_started == 1) {
                    resume_race_clock();
                }
            }
        } else {
            FUN_005117d0();
            FUN_00487f10();
            if (network_mode != 0) {
                if (network_player == 0) {
                    DAT_00645fd0 = 0;
                    FUN_00513270();
                    goto end;
                }
            } else {
                show_pit_stops(0, FUN_0051bd00(0), 1);
            }
        }
    end:
        ;
    }
}
