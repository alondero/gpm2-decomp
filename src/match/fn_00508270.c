// MATCH: exact
// Oracle function at virtual address 0x00508270.

void close_timed_notice();

void connection_question_answered(int param_1, int *param_2)
{
    if (param_2[4] == 1) {
        close_timed_notice();
    }
}
