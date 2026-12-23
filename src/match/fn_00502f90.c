// MATCH: exact
// Oracle function at virtual address 0x00502f90.

extern char session_started;
void enter_race();
void wait_to_enter_race();

void enter_race_answered(int *param_1, int *param_2, char *param_3)
{
    int the_unread;
    int unread;
    int this_unread;
    this_unread = *(int *)((char *)param_1 + 0xa);
    the_unread = *(int *)((char *)param_1 + 6);
    unread = *param_2;
    switch (*(int *)((char *)param_2 + 0x10)) {
    case 0:
        break;
    case 0x3a:
        session_started = *param_3;
        if (*param_2 == 0) {
            if (session_started != 0) {
                enter_race();
            } else {
                wait_to_enter_race();
            }
        }
        break;
    }
}
