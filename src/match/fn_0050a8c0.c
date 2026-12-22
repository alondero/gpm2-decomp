// MATCH: exact
// Oracle function at virtual address 0x0050a8c0.

extern int notice_stack[];
extern int notice_stack_count;
extern int network_player[];

void mark_notice_answered(int param_1, int param_2)
{
    int pp;

    if (0) {
        if (notice_stack_count != 0) {
            if (notice_stack_count >= 0x32) {
                notice_stack_count = 0;
            }
            pp = (int)&notice_stack[(notice_stack_count - 1) * 7];
            *(int *)pp = param_1;
            *(int *)(pp + 4) = *(int *)(pp + 4) + 1;
            *(int *)(pp + 8) = *(int *)(pp + 8) + 1;
            if (network_player[0] == param_2) {
                *(int *)(pp + param_2 * 4 + 0xc) = 2;
            } else {
                *(int *)(pp + param_2 * 4 + 0xc) = 1;
            }
        }
    }
}
