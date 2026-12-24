// MATCH: exact
// Oracle function at virtual address 0x00508270.

#include "question.h"

void close_timed_notice();

void connection_question_answered(int packet, struct network_question *question)
{
    if (question->kind == QUESTION_ARE_YOU_THERE) {
        close_timed_notice();
    }
}
