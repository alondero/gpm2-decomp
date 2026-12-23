// MATCH: exact
// Oracle function at virtual address 0x005072d0.

#include "packet.h"
#include "network_state.h"
#include "question.h"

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
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern char kept_packet_flags[];
extern char kept_packet_answered[];
extern int main_window;
extern char kept_packet_waiting[];
extern int chat_to_top_on_message;
extern int chat_ping_on_message;
extern int chat_centre_on_message;
extern int centre_window();
extern int release_kept_packet();
extern int send_packet();
extern int end_closing_dialog();
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall MessageBeep(int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void link_event(struct packet_header *packet, int *data)
{
    struct network_answer *their_answer;
    int line;
    int unread_text;
    struct asked_question *asked;
    int question;
    struct network_answer this_answer;
    int unread_data;

    unread_text = (int)data;
    question = (int)data;
    asked = (struct asked_question *)data;
    unread_data = question;
    their_answer = (struct network_answer *)question;
    switch (packet->type) {
    case 0:
        line = SendMessageA(network.log_list, 0x180, 0, data);
        SendMessageA(network.log_list, 0x186, line, 0);
        if (network.player != packet->player) {
            if (chat_to_top_on_message != 0) {
                MessageBeep(0);
            }
            if (chat_ping_on_message != 0) {
                BringWindowToTop(network.chat_window);
            }
            if (chat_centre_on_message != 0) {
                centre_window(network.chat_window, main_window);
            }
        }
        return;
    case 8:
        *(char *)(kept_packet_answered + packet->player + *data * 0x32) = 1;
        (*(int *)(kept_packet_waiting + *data * 0x32))--;
        if (*(int *)(kept_packet_waiting + *data * 0x32) == 0) {
            release_kept_packet(*data);
            if ((*(unsigned char *)(kept_packet_flags + *data * 0x32) & 1) != 0) {
                end_closing_dialog();
            }
        }
        return;
    case 0xa:
        send_packet(9, 0, packet->player, 0, *data);
        return;
    case 9:
        return;
    case 1:
        return;
    case 3:
        if (network.event_handler != 0) {
            network.event_handler(question, (int)&this_answer);
        }
        send_packet(4, 0, packet->player, 0, (int)&this_answer);
        return;
    case 4:
        their_answer->came = 1;
        their_answer->kind = outgoing_transfer.question.kind;
        outgoing_transfer.answers[packet->player] = *their_answer;
        outgoing_transfer.done++;
        if (outgoing_transfer.done >= outgoing_transfer.sent && outgoing_transfer.finished != 0 && outgoing_transfer.sent != 0) {
            (*(int (*)())outgoing_transfer.finished)((int)&outgoing_transfer);
        }
        return;
    case 5:
        if (network.extra_handler != 0) {
            network.extra_handler(packet, &asked->question, (int)&this_answer);
        }
        send_packet(6, 0, packet->player, 0, this_answer.data, this_answer.value);
        return;
    case 6:
        if (player_question.answered != 0) {
            (*(int (*)())player_question.answered)(packet, (int)&player_question.question, data);
        }
        return;
    case 7:
        if (network.event_handler != 0) {
            network.event_handler(question, (int)&this_answer);
        }
        return;
    default:
        if (network.packet_handler != 0) {
            network.packet_handler(packet, data);
        }
        return;
    }
}
