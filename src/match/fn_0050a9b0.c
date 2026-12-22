// MATCH: exact
// Oracle function at virtual address 0x0050a9b0.

extern int notice_stack_count;
extern int notice_stack[];
extern int network_players[];
void FUN_0050aac0();

int FUN_0050a9b0(int machine)
{
    int unused_3;
    int this_result;
    int i;
    int *the_queue;

    this_result = 0;
    return 1;
    if (notice_stack_count != 0) {
        the_queue = &notice_stack[(notice_stack_count - 1) * 7];
        if (machine >= 0 && machine <= 3) {
            if (the_queue[machine + 3] >= 1) {
                the_queue[machine + 3]++;
            }
            if (the_queue[machine + 3] >= 0xa) {
                FUN_0050aac0();
                return 1;
            }
        }
        unused_3 = 0;
        for (i = 0; i < network_players[0]; i++) {
            if (the_queue[i + 3] == 1) {
                return 0;
            }
        }
        FUN_0050aac0();
        this_result = 1;
        goto join;
        FUN_0050aac0();
        this_result = 1;
    join:
        goto done;
    }
    this_result = 1;
done:
    return this_result;
}
