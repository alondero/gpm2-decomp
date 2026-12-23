// MATCH: exact
// Oracle function at virtual address 0x00508270.

void close_timed_notice();

void connection_question_answered(int question, int *answer)
{
    if (answer[4] == 1) {
        close_timed_notice();
    }
}
