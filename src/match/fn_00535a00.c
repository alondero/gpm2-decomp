// MATCH: exact
// Oracle function at virtual address 0x00535a00.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int dde_queue[];
extern int dde_queue_type[];
extern int dde_queue_machine[];
extern int dde_queue_data[];
extern int dde_queue_length;
extern int dde_queue_size[];
extern int network_mode;
void cull_packets();
int packet_must_be_kept();
void remove_repeated_dde_packets();

void cull_dde_packets(void)
{
    int p;
    int message;
    int i;

    if (network_mode != 0) {
        if (network_mode == 0x63 || network_mode == 1) {
            cull_packets();
        }
    } else {
        return;
    }
    for (i = 0; dde_queue_length > i; i++) {
        message = dde_queue_type[i];
        if (packet_must_be_kept(message) != 0) {
        } else {
            dde_queue_length--;
            for (p = i; dde_queue_length > p; p++) {
                dde_queue_type[p] = dde_queue_type[p + 1];
                dde_queue[p] = dde_queue[p + 1];
                dde_queue_machine[p] = dde_queue_machine[p + 1];
                dde_queue_data[p] = dde_queue_data[p + 1];
                dde_queue_size[p] = dde_queue_size[p + 1];
            }
            dde_queue[dde_queue_length] = 0;
            i--;
        }
    }
    remove_repeated_dde_packets();
}
