// MATCH: exact
// Oracle function at virtual address 0x0050a8c0.

extern int notice_stack[];
extern int notice_stack_count;
extern int network_player[];

void mark_notice_answered(int answer, int player)
{
    int notice;

    if (0) {
        if (notice_stack_count != 0) {
            if (notice_stack_count >= 0x32) {
                notice_stack_count = 0;
            }
            notice = (int)&notice_stack[(notice_stack_count - 1) * 7];
            *(int *)notice = answer;
            *(int *)(notice + 4) = *(int *)(notice + 4) + 1;
            *(int *)(notice + 8) = *(int *)(notice + 8) + 1;
            if (network_player[0] == player) {
                *(int *)(notice + player * 4 + 0xc) = 2;
            } else {
                *(int *)(notice + player * 4 + 0xc) = 1;
            }
        }
    }
}
