// MATCH: exact
// Oracle function at virtual address 0x00503030.

extern int question_data;
extern int session_started;
void close_timed_notice();

void keep_question_data(int *question, int *answer, int *reply)
{
    int the_unread;
    int unread;
    int this_unread;
    the_unread = *(int *)((char *)question + 2);
    unread = *(int *)((char *)question + 6);
    this_unread = *answer;
    switch (*(int *)((char *)answer + 0x10)) {
    case 0:
        break;
    case 1:
        *reply = 1;
        *(int *)((char *)reply + 0xc) = (int)&question_data;
        close_timed_notice();
        break;
    case 0x3a:
        *reply = 1;
        *(int *)((char *)reply + 0xc) = (int)&session_started;
        break;
    }
}
