// MATCH: exact
// Oracle function at virtual address 0x0050a690.

extern int network_mode;
extern unsigned char session_type;
int answer_arrived_packets();
int finish_network_transfer();
int start_network_transfer();
int close_notice();

void __stdcall notice_timer(int param_1, int param_2, int param_3, int param_4)
{
    int header[6];

    if (network_mode != 0) {
        if (session_type != 0) {
            header[4] = 0x75;
            start_network_transfer(0xfe, 0, header, finish_network_transfer);
        } else {
            close_notice();
            answer_arrived_packets();
        }
    }
}
