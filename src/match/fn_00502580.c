// MATCH: exact
// Oracle function at virtual address 0x00502580.

#include "question.h"

int finish_network_transfer();
int start_network_transfer();

void tell_players_ready()
{
    struct network_question header;

    header.kind = 1;
    start_network_transfer(0xfe, 0, &header, finish_network_transfer);
}
