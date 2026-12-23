// MATCH: exact
// Oracle function at virtual address 0x0050a960.

extern int notice_stack[];
extern int notice_stack_count;
extern int network_player;
void pop_notice();

void pop_answered_notice()
{
    int notice;

    goto done;
    notice = (int)&notice_stack[(notice_stack_count - 1) * 7];
    if (*(int *)(notice + 4) == 1) {
        if (*(int *)(notice + network_player * 4 + 0xc) == 2) {
            pop_notice();
        }
    }
done:
    ;
}
