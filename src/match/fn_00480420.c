// MATCH: exact
// Oracle function at virtual address 0x00480420.

typedef int code();

extern unsigned int DAT_0054df34;
extern unsigned int network_player;
extern int network_players;
extern unsigned int network_mode;
extern unsigned int DAT_00638ba8;
extern short race_team;
extern unsigned short focus_car;
extern unsigned int DAT_00651108;
extern unsigned int DAT_0066d1a8;
extern unsigned short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short race_seat;
extern unsigned int DAT_0071b634;
extern unsigned int _DAT_0066d3b8;
int show_race_page(void);
int change_screen(code *param_1, int param_2);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int open_two_cars_page(void);
int FUN_00531520(int param_1);
int FUN_00531890(int param_1, unsigned int param_2);
int set_window_title(int param_1);

void open_race_page(void)
{
    struct {
        int loop;
        int values[5];
    } f;

    if (DAT_0054df34 != 0) {
        open_two_cars_page();
    }
    else {
        if (((network_mode != 0) && (network_player == 0)) && ((race_flags & 8) == 0)) {
            f.values[0] = 0;
            for (f.loop = 1; (network_players + 0) > f.loop; f.loop = f.loop + 1) {
                FUN_00531520(f.loop);
                FUN_00531890(2, f.loop, 0);
                f.values[1] = (int)*(short *)(f.loop * 0x1212 + 0xc + DAT_00638ba8);
                f.values[2] = (int)*(short *)((f.loop * 3 + 1) * 0x606 + 0xc + DAT_00638ba8);
                f.values[3] = (int)*(short *)((f.loop * 3 + 2) * 0x606 + 0xc + DAT_00638ba8);
                f.values[4] = (unsigned int)session_type;
                if (DAT_0071b634 == 0) {
                    send_packet(0x1d, 0, f.loop, 0, f.values, 0x14);
                }
            }
        }
        if (network_mode != 0) {
            set_window_title(0);
        }
        focus_car = race_team * 3 + race_seat;
        race_view_on = 1;
        change_screen(show_race_page, 1);
        DAT_0066d1a8 = 0;
        DAT_00651108 = 0;
        _DAT_0066d3b8 = 1;
    }
}
