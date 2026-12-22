// MATCH: exact
// Oracle function at virtual address 0x005025b0.

extern int arriving_header;
extern int arriving_kind;
extern int arriving_sent[];
extern int arriving_done;
extern int arriving_answers[];
extern int arriving_answer_came[];
extern int player_team;
void finish_network_transfer();
int send_packet();

void answer_arrived_packets()
{
    int count;

    count = 0;
    if (arriving_sent[0] == 0 && arriving_done == 0) {
        return;
    }
    while (arriving_sent[0] > arriving_done) {
        arriving_done++;
        arriving_answer_came[count * 6] = 1;
        if (arriving_kind == 0x75) {
            arriving_answers[count * 6] = 0;
        } else {
            arriving_answers[count * 6] = 1;
        }
        finish_network_transfer(&arriving_header);
        count++;
    }
    send_packet(0x78, 0, 0xfe, 0, &player_team, 2);
}
