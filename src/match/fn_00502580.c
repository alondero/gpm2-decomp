// MATCH: exact
// Oracle function at virtual address 0x00502580.

#include "question.h"
#include "message_type.h"

int finish_network_transfer();
int start_network_transfer();

void tell_players_ready()
{
    struct network_question header;

    header.kind = QUESTION_ARE_YOU_THERE;
    start_network_transfer(TO_OTHERS, 0, &header, finish_network_transfer);
}
