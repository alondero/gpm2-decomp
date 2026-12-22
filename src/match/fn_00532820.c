// MATCH: exact
// Oracle function at virtual address 0x00532820.

extern int network_player;
extern int network_mode;
extern int race_list_owner;
extern short focus_car;
extern int page_choice_1;
void send_view_5(int value);
int send_packet();
void start_race_list_timer(int argument);
void show_race_list_page();

void request_race_list_page()
{
    int data[4];

    race_list_owner = 0xc8;
    send_view_5(network_player);
    if (network_mode != 0) {
        data[0] = 7;
        data[1] = page_choice_1;
        data[2] = focus_car;
        data[3] = network_player;
        send_packet(0x1d, 0, 0xfc, 0, data, 0x10);
        if (network_player != 0 && network_mode == 2) {
            start_race_list_timer(page_choice_1);
        }
        goto end;
    } else {
        show_race_list_page();
    }
end: ;
}
