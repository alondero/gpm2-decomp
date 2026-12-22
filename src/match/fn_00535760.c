// MATCH: exact
// Oracle function at virtual address 0x00535760.

extern int network_player;
extern int dde_queue_length;
extern int dde_queue[];
extern int DAT_005498f0[];
extern int dde_queue_machine[];
extern int dde_queue_size[];
extern int dde_queue_data[];
int FUN_00535b30();

int FUN_00535760(int param_1, int param_2, int param_3, int param_4)
{
    int i;
    int jj;

    if (network_player != 0) {
        return 0;
    }
    for (i = 0; (i + 0) < dde_queue_length; i++) {
        jj = dde_queue[i];
        if (DAT_005498f0[i] != param_2) {
            goto next;
        }
        if (dde_queue_machine[i] == param_1) {
            dde_queue[i] = FUN_00535b30(i);
            if (dde_queue[i] != 0) {
                dde_queue_size[i] = param_4;
                dde_queue_data[i] = param_3;
                dde_queue_machine[i] = param_1;
                DAT_005498f0[i] = param_2;
            } else {
                dde_queue[i] = jj;
                return 0;
            }
            return 1;
        }
    next:
        goto after;
    after:
        ;
    }
    return 0;
}
