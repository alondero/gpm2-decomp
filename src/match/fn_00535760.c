// MATCH: exact
// Oracle function at virtual address 0x00535760.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int network_player;
extern int dde_queue_length;
extern int dde_queue[];
extern int dde_queue_type[];
extern int dde_queue_machine[];
extern int dde_queue_size[];
extern int dde_queue_data[];
int make_dde_data();

int replace_dde_packet(int machine, int type, int data, int size)
{
    int i;
    int jj;

    if (network_player != 0) {
        return 0;
    }
    for (i = 0; i < dde_queue_length; i++) {
        jj = dde_queue[i];
        if (dde_queue_type[i] != type) {
            goto next;
        }
        if (dde_queue_machine[i] == machine) {
            dde_queue[i] = make_dde_data(i);
            if (dde_queue[i] != 0) {
                dde_queue_size[i] = size;
                dde_queue_data[i] = data;
                dde_queue_machine[i] = machine;
                dde_queue_type[i] = type;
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
