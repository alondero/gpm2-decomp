// MATCH: exact
// Oracle function at virtual address 0x0052b4d0.

extern int network_player;
extern int network_mode;
extern short focus_car;
extern int page_choice_1;
void show_page();
void set_cursor();
int send_packet();

void FUN_0052b4d0(int param_1)
{
    int data[3];

    page_choice_1 = param_1;
    if (network_mode != 0 && network_player != 0) {
        focus_car = page_choice_1;
        set_cursor(0x7f02);
        data[0] = 7;
        data[1] = 0xb;
        data[2] = (unsigned char)focus_car;
        send_packet(0x1d, 0, 0xfc, 0, data, 0xc);
    } else {
        show_page(0);
    }
}
