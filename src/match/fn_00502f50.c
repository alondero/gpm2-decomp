// MATCH: exact
// Oracle function at virtual address 0x00502f50.

#include "question.h"

int enter_race_answered();
int ask_other_players();

void ask_to_enter_race()
{
    struct network_question question;

    question.kind = 1;
    question.value = 2;
    ask_other_players(0xfc, 0, &question, enter_race_answered);
}
