// MATCH: exact
// Oracle function at virtual address 0x00507f10.

struct rec24 { int x[6]; };
extern int player_question[];
int send_packet();

void ask_other_players(int target, int send_options, int question, int answer_call)
{
    int the_send_options;

    the_send_options = 0;
    player_question[0] = answer_call;
    *(struct rec24 *)&player_question[1] = *(struct rec24 *)question;
    if ((send_options & 1) != 0) {
        the_send_options |= 1;
        send_options &= ~1;
    }
    send_packet(5, the_send_options, target, send_options | 4, player_question);
}
