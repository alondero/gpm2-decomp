// MATCH: exact
// Oracle function at virtual address 0x00502670.

extern char app_title[];
extern char draw_illegal_car_letter_page[];
extern int arriving_sent;
extern int arriving_done;
extern int packet_count;
extern int network_player;
extern int page_draw;
extern char stages_to_play;
extern int illegal_letter_number;
extern char text_buffer[];
extern short player_team;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int show_main_page();
extern int open_offer_after_transfer();
extern int show_message();
extern int show_sponsor_zones_page();
extern int stop_go_to_race_timer();
extern int show_race_announcement_page();
extern int close_waiting_notice();
extern int stop_notice_timer();
extern int send_link_lobby_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void finish_network_transfer(int transfer)
{
    int local_1;
    int text_4;
    int k;
    int transfer_came;
    int local_c;

    k = 0;
    transfer_came = 1;
    local_1 = *(int *)(transfer + 0x10);
    local_c = transfer + 0x20;
    for (; k < 4; k++) {
        if (*(int *)(local_c + 0x14) != 0) {
            switch (local_1) {
            case 0:
                break;
            case 0x47:
                if (*(int *)(local_c) == 1) {
                    transfer_came = 0;
                }
                break;
            case 0x4d:
                if (*(int *)(local_c) == 1) {
                    transfer_came = 0;
                }
                break;
            case 0x32:
                if (*(int *)(local_c) == 1) {
                    transfer_came = 0;
                }
                break;
            case 0x75:
                if (*(int *)(local_c) == 0) {
                    transfer_came = 0;
                }
                break;
            }
        }
        local_c += 0x18;
    }
    if (*(int *)(transfer + 0x18) < *(int *)(transfer + 0x1c)) {
        packet_count = 0;
    }
    if (*(int *)(transfer + 0x18) == *(int *)(transfer + 0x1c)) {
        arriving_sent = 0;
        arriving_done = 0;
        switch (local_1) {
        case 0:
            switch (transfer_came) {
                break;
            }
            return;
        case 0x47:
            close_waiting_notice();
            open_offer_after_transfer(transfer_came == 0 ? 0 : 1);
            return;
        case 0x4d:
            close_waiting_notice();
            show_sponsor_zones_page(transfer_came);
            return;
        case 0x32:
            close_waiting_notice();
            stop_go_to_race_timer();
            if (transfer_came != 0) {
                LoadStringA(app_instance, 0x3b26, (int)text_buffer, 0xff);
                text_4 = (int)text_buffer;
                show_message(main_window, text_4, app_title, 0);
                if (ui_mode == 0xb && page_draw == (int)draw_illegal_car_letter_page && illegal_letter_number == 0xa) {
                    player_team = network_player;
                    show_main_page();
                }
            }
            else {
                stages_to_play = *(char *)(transfer + 0x28);
                show_race_announcement_page();
            }
            return;
        case 0x75:
            if (transfer_came != 0) {
                close_waiting_notice();
                send_link_lobby_packet();
                stop_notice_timer();
            }
            else {
                return;
            }
            return;
        }
    }
}
