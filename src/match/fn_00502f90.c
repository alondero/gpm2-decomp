// MATCH: exact
// Oracle function at virtual address 0x00502f90.

extern char session_started;
void enter_race();
void wait_to_enter_race();

void enter_race_answered(int *question, int *answer, char *reply)
{
    int the_unread;
    int unread;
    int this_unread;
    this_unread = *(int *)((char *)question + 0xa);
    the_unread = *(int *)((char *)question + 6);
    unread = *answer;
    switch (*(int *)((char *)answer + 0x10)) {
    case 0:
        break;
    case 0x3a:
        session_started = *reply;
        if (*answer == 0) {
            if (session_started != 0) {
                enter_race();
            } else {
                wait_to_enter_race();
            }
        }
        break;
    }
}
