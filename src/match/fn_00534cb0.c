// MATCH: exact
// Oracle function at virtual address 0x00534cb0.

extern int dde_queue_length[];
extern int dde_queue_place;
extern int dde_queue[];
extern int DAT_00548904[];
extern int dde_queue_size[];
extern int DAT_0054cf94[];
extern int dde_queue_data[];
extern int DAT_0054bb64[];
extern int dde_queue_machine[];
extern int DAT_0054a8a4[];
extern unsigned char dde_is_ready;
extern int packet_topic;
extern int dde_topic;
extern int dde_instance;
void FUN_00535420();
int FUN_0050a9b0();
void FUN_00537b30();
void FUN_00537b70();
void post_dde_advise();

void send_next_dde_packet(int machine)
{
    int i;

    FUN_00535420();
    if (FUN_0050a9b0(machine) == 0) {
        return;
    }
    if (dde_queue_length[0] != 0) {
        FUN_00537b30(dde_queue[dde_queue_place]);
        dde_queue_length[0]--;
        for (i = 0; i < (dde_queue_length[0] + 0); i++) {
            dde_queue[i] = DAT_00548904[i];
            dde_queue_size[i] = DAT_0054cf94[i];
            dde_queue_data[i] = DAT_0054bb64[i];
            dde_queue_machine[i] = DAT_0054a8a4[i];
        }
        dde_queue[dde_queue_length[0]] = 0;
    }
    FUN_00537b70();
    if (dde_queue[dde_queue_place] != 0) {
        dde_is_ready = 1;
        post_dde_advise(dde_instance, dde_topic, packet_topic);
    } else {
        dde_is_ready = 1;
    }
}
