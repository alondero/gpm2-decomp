// MATCH: exact
// Oracle function at virtual address 0x00509060.

extern char outgoing_packet[];
extern char DAT_00541ea9;
extern char DAT_00541eaa;
extern int outgoing_data;
extern char DAT_0054e9b0[];
extern int DAT_0055d410;
extern int packet_write_point;
extern char file_being_sent[];
extern char DAT_0057b2a0[];
extern int DAT_0057b2a6;
extern int link_app;
extern int network_mode;
extern char packet_length;
extern char link_packet[];
extern int DAT_0071b984;
extern char file_send_requested;
extern int send_with_baton(char);
extern int add_packet_byte(char);
extern int add_packet_bytes();
extern int log_network_text();
extern int wait_for_other_players();
extern int __fastcall FUN_0053a1d0(int, int, int);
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
            DAT_0055d410 = DAT_0071b984;
            break;
        case 4:
            log_network_text("M_ZMODEM_REC");
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            the_size = 0x20;
            DAT_0055d410 = (int)file_being_sent;
            file_send_requested = 1;
            wait_for_other_players();
            break;
        case 2:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            memcpy((int)link_packet, (int)DAT_0057b2a0, 0x12);
            memcpy((int)(link_packet + 0x12), outgoing_data, DAT_0057b2a6);
            the_size = DAT_0057b2a6 + 0x12;
            DAT_0055d410 = (int)link_packet;
            break;
        case 3:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            if (size == 0x63) {
                the_size = 1;
                DAT_0055d410 = (int)&the_size;
            }
            else {
                the_size = 0x78;
                DAT_0055d410 = (int)(DAT_0054e9b0 + size * 0x78);
            }
            break;
        case 5:
        case 6:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            the_size = (char)size;
            DAT_0055d410 = (int)link_packet;
            break;
        default:
            the_size = 1;
            DAT_0055d410 = (int)&the_size;
            break;
        }
        add_packet_byte(0);
        add_packet_byte(0);
        add_packet_byte(0);
        add_packet_byte(size);
        add_packet_byte(kind);
        add_packet_bytes(the_size, DAT_0055d410);
        *(char *)outgoing_packet = packet_length;
        local_c = FUN_0053a1d0((unsigned char)packet_length, 0, (int)outgoing_packet) & 0xffff;
        DAT_00541eaa = (char)local_c;
        *(unsigned int *)&local_c >>= 8;
        DAT_00541ea9 = (char)local_c;
        send_with_baton(kind);
    }
}
