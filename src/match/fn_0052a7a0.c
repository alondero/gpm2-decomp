// MATCH: exact
// Oracle function at virtual address 0x0052a7a0.

extern int network_player;
extern int network_mode;
extern short two_cars_view_on;
extern int active_control;
int send_packet();
void return_to_race_page();
void open_two_cars_page();

void car_data_page_action()
{
    int data[2];

    if (active_control != 0) {
        if (network_mode != 0) {
            data[0] = 6;
            data[1] = 0;
            send_packet(0x1d, 0, 0xfe, 0, data, 8);
        }
        if (two_cars_view_on != 0) {
            if (network_mode != 0 && network_player != 0) {
                two_cars_view_on = 0;
            }
            open_two_cars_page();
        } else {
            return_to_race_page();
        }
    }
}
