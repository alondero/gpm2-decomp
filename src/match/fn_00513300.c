// MATCH: exact
// Oracle function at virtual address 0x00513300.

extern unsigned int network_mode;
extern unsigned int DAT_00638ba8;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char session_started;
extern unsigned int sending_all_pit_stops;
extern unsigned int pit_stops_expected;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int pit_choice_is_fixed(int player, int slot);
int show_pit_stops(int team, unsigned int seat, int param_3);
int send_team_cars(int team);

void send_pit_stops(int target, unsigned int seat, unsigned int param_3)
{
    unsigned int local_12;
    unsigned int data_o;
    unsigned int local_6;
    unsigned int local_8;
    unsigned int local_9;
    int local_18;
    int local_7;
    unsigned int local_38;
    unsigned int local_3;
    unsigned int local_4;
    int local_14;
    unsigned int local_5;
    unsigned int the_seat;
    int local_1;
    int local_2;
    unsigned int local_10;

    data_o = 2;
    local_7 = (int)session_started;
    local_6 = (unsigned int)session_type;
    local_38 = 0;
    local_10 = 0;
    local_5 = 0;
    the_seat = seat;
    local_4 = param_3;
    local_3 = (unsigned int)race_flags;
    local_2 = sending_all_pit_stops;
    local_1 = 0;
    local_18 = 0;
    local_14 = 0;
    local_9 = 0;
    local_12 = 0;
    local_8 = 0;
    if (network_mode != 0) {
        send_team_cars(target);
        local_38 = pit_choice_is_fixed(target, 0);
        local_10 = pit_choice_is_fixed(target, 1);
        local_5 = pit_choice_is_fixed(target, 2);
        local_1 = (int)*(short *)(target * 0x1212 + 6 + DAT_00638ba8);
        local_18 = (int)*(short *)((target * 3 + 1) * 0x606 + 6 + DAT_00638ba8);
        local_14 = (int)*(short *)((target * 3 + 2) * 0x606 + 6 + DAT_00638ba8);
        local_9 = (unsigned int)*(unsigned char *)(target * 0x1212 + 0x21 + DAT_00638ba8);
        local_12 = (unsigned int)*(unsigned char *)((target * 3 + 1) * 0x606 + 0x21 + DAT_00638ba8);
        local_8 = (unsigned int)*(unsigned char *)((target * 3 + 2) * 0x606 + 0x21 + DAT_00638ba8);
        if ((sending_all_pit_stops == 0) && (pit_stops_expected != 0)) {
        }
        else {
            send_packet(0x1d, 0, target, 0, &data_o, 0x40);
        }
        goto done;
        show_pit_stops(target, seat, 1);
    }
done:
    ;
}
