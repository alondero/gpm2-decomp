// MATCH: exact
// Oracle function at virtual address 0x00502f50.

int enter_race_answered();
int ask_other_players();

void ask_to_enter_race()
{
    int question[6];

    question[4] = 1;
    question[0] = 2;
    ask_other_players(0xfc, 0, question, enter_race_answered);
}
