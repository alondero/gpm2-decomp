// MATCH: exact
// Oracle function at virtual address 0x00509970.

extern unsigned char packet_buffer[];
extern int packet_count;
extern int link_app;
extern int network_mode;
extern int serial_transfer_wanted;
extern char packet_is_being_sent;
extern char serial_link_is_busy;
extern char file_send_requested;
extern unsigned char serial_poll_is_running;
void read_serial_link();
void watch_serial_link();

void poll_serial_link(void)
{
    int open_port;
    int the_flag;
    int the_unread;

    open_port = *(int *)(link_app + 0x866);
    if (packet_is_being_sent != 0 || open_port == 0) {
        return;
    }
    if (serial_poll_is_running != 0) {
        return;
    }
    if (file_send_requested > 0 && (packet_count == 0 || serial_transfer_wanted != 0)) {
    } else {
    }
    if (network_mode == 0x63 || network_mode == 1) {
        the_flag = 1;
    } else {
        the_flag = 0;
    }
    if (the_flag == 0 || serial_link_is_busy == 1) {
        return;
    }
    serial_poll_is_running = 1;
    the_unread = (*(int (__fastcall **)(int, int, int))(open_port + 0x5c))(open_port, (int)packet_buffer, 0x7f);
    if (*(unsigned int *)(open_port + 0x18) > 0) {
        packet_buffer[*(int *)(open_port + 0x18)] = 0;
        if (packet_buffer[0] == 0xab) {
            read_serial_link();
        }
    }
    watch_serial_link();
    serial_poll_is_running = 0;
}
