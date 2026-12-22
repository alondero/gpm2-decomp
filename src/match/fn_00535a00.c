// MATCH: exact
// Oracle function at virtual address 0x00535a00.

extern int dde_queue[];
extern int DAT_005498f0[];
extern int dde_queue_machine[];
extern int dde_queue_data[];
extern int dde_queue_length;
extern int dde_queue_size[];
extern int network_mode;
void cull_packets();
int FUN_00535870();
void FUN_00537b70();

void FUN_00535a00(void)
{
    int p;
    int mm;
    int i;

    if (network_mode != 0) {
        if (network_mode == 0x63 || network_mode == 1) {
            cull_packets();
        }
    } else {
        return;
    }
    for (i = 0; dde_queue_length > (i + 0); i++) {
        mm = DAT_005498f0[i];
        if (FUN_00535870(mm) != 0) {
        } else {
            dde_queue_length--;
            for (p = i; dde_queue_length > (p + 0); p++) {
                DAT_005498f0[p] = DAT_005498f0[p + 1];
                dde_queue[p] = dde_queue[p + 1];
                dde_queue_machine[p] = dde_queue_machine[p + 1];
                dde_queue_data[p] = dde_queue_data[p + 1];
                dde_queue_size[p] = dde_queue_size[p + 1];
            }
            dde_queue[dde_queue_length] = 0;
            i--;
        }
    }
    FUN_00537b70();
}
