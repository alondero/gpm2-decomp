// MATCH: exact
// Oracle function at virtual address 0x00537b70.

extern int network_player;
extern int dde_queue_length[];
extern int dde_queue[];
extern int dde_queue_type[];
extern int dde_queue_machine[];
extern int dde_queue_data[];
extern int dde_queue_size[];

void FUN_00537b70(void)
{
    int i;
    struct pair {
        int zz;
        int i;
    } pp;

    if (0) {
        if (network_player != 0) {
            goto done;
        }
        for (i = 0; dde_queue_length[0] > i; i++) {
            if (dde_queue[i] != 0) {
                pp.zz = i;
                for (pp.i = i + 1; pp.i < dde_queue_length[0]; pp.i++) {
                    if (dde_queue[0 + (i * 1)] == dde_queue[pp.i]) {
                        dde_queue[pp.zz] = 0;
                        pp.zz = pp.i;
                    }
                }
            }
        }
        for (i = 0; dde_queue_length[0] > i; i++) {
            if (dde_queue[i] == 0) {
                for (pp.i = i; pp.i < dde_queue_length[0]; pp.i++) {
                    dde_queue_type[pp.i] = dde_queue_type[pp.i + 1];
                    dde_queue[pp.i] = dde_queue[pp.i + 1];
                    dde_queue_machine[pp.i] = dde_queue_machine[pp.i + 1];
                    dde_queue_data[pp.i] = dde_queue_data[pp.i + 1];
                    dde_queue_size[pp.i] = dde_queue_size[pp.i + 1];
                }
                i--;
                dde_queue_length[0]--;
            }
        }
    done:;
    }
}
