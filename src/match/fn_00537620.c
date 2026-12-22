// MATCH: exact
// Oracle function at virtual address 0x00537620.

extern int network_player;
extern int poked_packet;
extern int dde_conversation;
extern int can_send_string;
int __stdcall DdeGetData(int, int, int, int);
int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
int allocate();
void wait_for_network();
void send_dde_packet();
void release();
void link_event();

void receive_dde_packet(int data)
{
    int the_service;
    int the_scan;
    int this_zero;
    int the_ptr;
    int data_5;
    int this_type;
    int the_zero2;

    data_5 = DdeGetData(data, 0, 0, 0);
    if (allocate(&the_ptr, data_5) == 0) {
        DdeGetData(data, the_ptr, data_5, 0);
        this_type = *(signed char *)the_ptr;
        if ((network_player + 0) != this_type) {
            the_scan = the_ptr + 1;
            if (*(int *)(the_scan + 2) != 0x4b && *(int *)(the_scan + 2) != 0x50) {
            } else {
                wait_for_network(0x5dc);
            }
            send_dde_packet(*(signed char *)the_ptr, the_ptr, data_5);
            release(&the_ptr);
            goto done;
        }
        poked_packet = 0;
        this_type = 1;
        link_event((this_type * 1) + the_ptr, (this_type * 1) + the_ptr + 0x12);
        release(&the_ptr);
    }
    if (network_player != 0 && poked_packet == 0) {
        the_service = network_player;
        this_zero = 0;
        the_zero2 = 0;
        DdeClientTransaction((int)&the_service, 4, dde_conversation, can_send_string, 1, 0x4090, -1, 0);
    }
done:
    ;
}
