// MATCH: exact
// Oracle function at virtual address 0x00506b90.

#include "question.h"

int send_packet();

void start_network_transfer(int target, int flags, struct network_question *question, int mode)
{
    int this_type;
    int i;

    outgoing_transfer.finished = mode;
    outgoing_transfer.sent = 0;
    outgoing_transfer.done = 0;
    for (i = 0; i < 4; i++) {
        outgoing_transfer.answers[i].came = 0;
    }
    outgoing_transfer.question = *question;
    if (mode == 0) {
        this_type = 7;
    } else {
        this_type = 3;
        flags |= 2;
    }
    send_packet(this_type, 1, target, flags, &outgoing_transfer, 0x84);
}
