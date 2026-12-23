// MATCH: exact
// Oracle function at virtual address 0x00503030.

#include "packet.h"
#include "question.h"

extern int question_data;
extern int session_started;
void close_timed_notice();

void keep_question_data(struct packet_header *packet, struct network_question *question, struct network_answer *answer)
{
    int the_unread;
    int unread;
    int this_unread;
    the_unread = packet->type;
    unread = packet->size;
    this_unread = question->value;
    switch (question->kind) {
    case 0:
        break;
    case 1:
        answer->value = 1;
        answer->data = (int)&question_data;
        close_timed_notice();
        break;
    case 0x3a:
        answer->value = 1;
        answer->data = (int)&session_started;
        break;
    }
}
