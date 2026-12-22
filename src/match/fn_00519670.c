// MATCH: exact
// Oracle function at virtual address 0x00519670.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int network_player;
extern int network_mode;
extern int race_list_owner;
extern short page_context;
extern short two_cars_view_on;
extern short player_team;
extern int scratch_buffer;
extern int active_control;
void load_file();
void dim_control();
void show_race_results_page();
void send_packet();
void set_cursor();
void return_to_race_page();
void open_two_cars_page();
void send_link_lobby_packet();

void race_list_page_action(void)
{
    switch (active_control) {
    case 0:
        break;
    case 1:
        if (network_mode != 0 && network_player == race_list_owner) {
            send_packet(0x64, 0, 0xfe, 0, &player_team, 1);
            dim_control(1, 1);
            set_cursor(0x7f02);
        }
        if (page_context == 10) {
            show_race_results_page();
        } else if (two_cars_view_on != 0) {
            open_two_cars_page();
        } else {
            load_file("tinycars.edy", scratch_buffer, 0x5a68);
            send_link_lobby_packet();
            return_to_race_page();
        }
        break;
    }
}
