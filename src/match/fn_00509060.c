// MATCH: exact
// Oracle function at virtual address 0x00509060.

extern char outgoing_packet[];
extern int outgoing_data;
extern char outgoing_blocks[];
extern int packet_source;
extern int packet_write_point;
extern char file_being_sent[];
extern char outgoing_event[];
extern int outgoing_event_size;
extern int link_app;
extern int network_mode;
extern char packet_length;
extern char link_packet[];
extern int baton_text;
extern char file_send_requested;
extern int send_with_baton(char);
extern int add_packet_byte(char);
extern int add_packet_bytes();
extern int log_network_text();
extern int wait_for_other_players();
extern int __fastcall block_checksum(int, int, int);
extern int memcpy();

void write_link_packet(char kind, int size)
{
    unsigned char the_size;
    int local_2;
    unsigned int local_c;

    local_2 = *(int *)(link_app + 0x866);
    if (!(network_mode == 0x63 || network_mode == 1 ? 1 : 0) || local_2 == 0) {
    }
    else {
        packet_length = 0;
        packet_write_point = (int)outgoing_packet;
        switch (kind) {
        case 1:
        case 7:
        case 0xa:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            the_size = 5;
            packet_source = baton_text;
            break;
        case 4:
            log_network_text("M_ZMODEM_REC");
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            the_size = 0x20;
            packet_source = (int)file_being_sent;
            file_send_requested = 1;
            wait_for_other_players();
            break;
        case 2:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            memcpy((int)link_packet, (int)outgoing_event, 0x12);
            memcpy((int)(link_packet + 0x12), outgoing_data, outgoing_event_size);
            the_size = outgoing_event_size + 0x12;
            packet_source = (int)link_packet;
            break;
        case 3:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            if (size == 0x63) {
                the_size = 1;
                packet_source = (int)&the_size;
            }
            else {
                the_size = 0x78;
                packet_source = (int)(outgoing_blocks + size * 0x78);
            }
            break;
        case 5:
        case 6:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            the_size = (char)size;
            packet_source = (int)link_packet;
            break;
        default:
            the_size = 1;
            packet_source = (int)&the_size;
            break;
        }
        add_packet_byte(0);
        add_packet_byte(0);
        add_packet_byte(0);
        add_packet_byte(size);
        add_packet_byte(kind);
        add_packet_bytes(the_size, packet_source);
        *(char *)outgoing_packet = packet_length;
        local_c = block_checksum((unsigned char)packet_length, 0, (int)outgoing_packet) & 0xffff;
        outgoing_packet[2] = (char)local_c;
        *(unsigned int *)&local_c >>= 8;
        outgoing_packet[1] = (char)local_c;
        send_with_baton(kind);
    }
}
