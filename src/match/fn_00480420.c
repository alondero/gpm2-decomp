// MATCH: exact
// Oracle function at virtual address 0x00480420.

typedef int code();

extern unsigned int prefers_two_cars_page;
extern unsigned int network_player;
extern int network_players;
extern unsigned int network_mode;
extern unsigned int DAT_00638ba8;
extern short race_team;
extern unsigned short focus_car;
extern unsigned int race_buttons_held;
extern unsigned int race_buttons_need_draw;
extern unsigned short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short race_seat;
extern unsigned int race_page_is_opened_by_packet;
extern unsigned int race_clock_needs_start;
int show_race_page(void);
int change_screen(code *draw, int fade);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int open_two_cars_page(void);
int send_team_cars(int team);
int send_car_places(int kind, unsigned int target);
int set_window_title(int mode);

void open_race_page(void)
{
    int the_values[5];
    int this_loop;

    if (prefers_two_cars_page != 0) {
        open_two_cars_page();
    }
    else {
        if (((network_mode != 0) && (network_player == 0)) && ((race_flags & 8) == 0)) {
            the_values[0] = 0;
            for (this_loop = 1; network_players > this_loop; this_loop = this_loop + 1) {
                send_team_cars(this_loop);
                send_car_places(2, this_loop, 0);
                the_values[1] = (int)*(short *)(this_loop * 0x1212 + 0xc + DAT_00638ba8);
                the_values[2] = (int)*(short *)((this_loop * 3 + 1) * 0x606 + 0xc + DAT_00638ba8);
                the_values[3] = (int)*(short *)((this_loop * 3 + 2) * 0x606 + 0xc + DAT_00638ba8);
                the_values[4] = (unsigned int)session_type;
                if (race_page_is_opened_by_packet == 0) {
                    send_packet(0x1d, 0, this_loop, 0, the_values, 0x14);
                }
            }
        }
        if (network_mode != 0) {
            set_window_title(0);
        }
        focus_car = race_team * 3 + race_seat;
        race_view_on = 1;
        change_screen(show_race_page, 1);
        race_buttons_need_draw = 0;
        race_buttons_held = 0;
        race_clock_needs_start = 1;
    }
}
