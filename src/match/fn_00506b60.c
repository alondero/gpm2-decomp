// MATCH: exact
// Oracle function at virtual address 0x00506b60.

#include "question.h"

int start_network_transfer();

void request_transfer(int target, int flags, struct network_question *question)
{
    start_network_transfer(target, flags, question, 0);
}
