// MATCH: exact
// Oracle function at virtual address 0x00506b90.

struct Fun00506b90Copy {
    int words[6];
};

extern int transfer_header[];
extern int transfer_packets_sent;
extern int transfer_packets_done;
extern int transfer_answer_came[];
extern int transfer_finished_call;
int send_packet();

void start_network_transfer(int a, int flags, int source, int mode)
{
    int this_type;
    int i;

    transfer_finished_call = mode;
    transfer_packets_sent = 0;
    transfer_packets_done = 0;
    for (i = 0; i < 4; i++) {
        transfer_answer_came[i * 6] = 0;
    }
    *(struct Fun00506b90Copy *)transfer_header = *(struct Fun00506b90Copy *)source;
    if (mode == 0) {
        this_type = 7;
    } else {
        this_type = 3;
        flags |= 2;
    }
    send_packet(this_type, 1, a, flags, transfer_header, 0x84);
}
