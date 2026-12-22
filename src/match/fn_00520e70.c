// MATCH: exact
// Oracle function at virtual address 0x00520e70.

extern int network_player;
extern int network_mode;
extern int tv_event_kind[];
extern int tv_event_car[];
extern int tv_event_other_car[];
extern int coverage_queue_length[];
void send_packet();

void FUN_00520e70(void)
{
    int *out_2;
    int the_buffer[250];
    int the_counter;

    out_2 = the_buffer;
    if (network_mode != 0 && network_player == 0) {
        *out_2 = coverage_queue_length[0];
        out_2 += 1;
        for (the_counter = 0; the_counter < coverage_queue_length[0] + 0; the_counter++) {
            *out_2 = tv_event_kind[the_counter * 4];
            out_2 += 1;
            *out_2 = tv_event_car[the_counter * 4];
            out_2 += 1;
            *out_2 = tv_event_other_car[the_counter * 4];
            out_2 += 1;
        }
        send_packet(0x42, 0, 0xfd, 0, the_buffer, (out_2 - the_buffer) * sizeof(int));
    }
}
