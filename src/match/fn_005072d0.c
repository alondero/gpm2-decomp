// MATCH: exact
// Oracle function at virtual address 0x005072d0.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern char kept_packet_waiting[];
extern char kept_packet_answered[];
extern char kept_packet_flags[];
extern char transfer_header[];
extern int transfer_packets_sent;
extern int transfer_packets_done;
extern char transfer_answers[];
extern int transfer_finished_call;
extern char player_question[];
extern int chat_window;
extern int log_list;
extern int network_player;
extern int link_event_handler;
extern int link_packet_handler;
extern int link_extra_handler;
extern int main_window;
extern int chat_to_top_on_message;
extern int chat_ping_on_message;
extern int chat_centre_on_message;
struct block_24 { char bytes[24]; };
extern int centre_window();
extern int release_kept_packet();
extern int send_packet();
extern int end_closing_dialog();
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall MessageBeep(int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void link_event(int event, int lparam)
{
    int lparam_2;
    int this_lparam;
    char unused_4[8];
    int lparam_4;
    int wparam_l;
    int lparam_5;
    int the_lparam;
    char unused_1[8];
    int this_data;
    int data;

    the_lparam = lparam;
    lparam_2 = lparam;
    lparam_5 = lparam;
    lparam_4 = lparam_2;
    this_lparam = lparam_2;
    switch (*(int *)(event + 2)) {
    case 0:
        wparam_l = SendMessageA(log_list, 0x180, 0, lparam);
        SendMessageA(log_list, 0x186, wparam_l, 0);
        if (((&network_player)[0] + 0) != *(int *)(event + 0xa)) {
            if (chat_to_top_on_message != 0) {
                MessageBeep(0);
            }
            if (chat_ping_on_message != 0) {
                BringWindowToTop(chat_window);
            }
            if (chat_centre_on_message != 0) {
                centre_window(chat_window, main_window);
            }
        }
        return;
    case 8:
        *(char *)(kept_packet_answered + *(int *)(event + 0xa) + *(int *)(lparam) * 0x32) = 1;
        (*(int *)(kept_packet_waiting + *(int *)(lparam) * 0x32))--;
        if (*(int *)(kept_packet_waiting + *(int *)(lparam) * 0x32) == 0) {
            release_kept_packet(*(int *)(lparam));
            if ((*(unsigned char *)(kept_packet_flags + *(int *)(lparam) * 0x32) & 1) != 0) {
                end_closing_dialog();
            }
        }
        return;
    case 0xa:
        send_packet(9, 0, *(int *)(event + 0xa), 0, *(int *)(lparam));
        return;
    case 9:
        return;
    case 1:
        return;
    case 3:
        if (link_event_handler != 0) {
            (*(int (*)())link_event_handler)(lparam_2, (int)&data);
        }
        send_packet(4, 0, *(int *)(event + 0xa), 0, (int)&data);
        return;
    case 4:
        *(int *)(this_lparam + 0x14) = 1;
        *(int *)(this_lparam + 0x10) = *(int *)((char *)transfer_header + 0x10);
        *(struct block_24 *)(transfer_answers + *(int *)(event + 0xa) * 0x18) = *(struct block_24 *)(this_lparam);
        transfer_packets_done++;
        if (transfer_packets_done >= transfer_packets_sent && transfer_finished_call != 0 && transfer_packets_sent != 0) {
            (*(int (*)())transfer_finished_call)((int)transfer_header);
        }
        return;
    case 5:
        if (link_extra_handler != 0) {
            (*(int (*)())link_extra_handler)(event, lparam_5 + 4, (int)&data);
        }
        send_packet(6, 0, *(int *)(event + 0xa), 0, this_data, data);
        return;
    case 6:
        if (*(int *)player_question != 0) {
            (*(int (*)())*(int *)player_question)(event, (int)(player_question + 4), lparam);
        }
        return;
    case 7:
        if (link_event_handler != 0) {
            (*(int (*)())link_event_handler)(lparam_2, (int)&data);
        }
        return;
    default:
        if (link_packet_handler != 0) {
            (*(int (*)())link_packet_handler)(event, lparam);
        }
        return;
    }
}
