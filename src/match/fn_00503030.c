// MATCH: exact
// Oracle function at virtual address 0x00503030.

extern int question_data;
extern int session_started;
void close_timed_notice();

void keep_question_data(int *param_1, int *param_2, int *param_3)
{
    int the_unread;
    int unread;
    int this_unread;
    the_unread = *(int *)((char *)param_1 + 2);
    unread = *(int *)((char *)param_1 + 6);
    this_unread = *param_2;
    switch (*(int *)((char *)param_2 + 0x10)) {
    case 0:
        break;
    case 1:
        *param_3 = 1;
        *(int *)((char *)param_3 + 0xc) = (int)&question_data;
        close_timed_notice();
        break;
    case 0x3a:
        *param_3 = 1;
        *(int *)((char *)param_3 + 0xc) = (int)&session_started;
        break;
    }
}
