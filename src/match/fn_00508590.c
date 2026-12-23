// MATCH: exact
// Oracle function at virtual address 0x00508590.

extern char outgoing_packet[];
extern unsigned char outgoing_packet_kind;
extern char packet_buffer[];
extern int link_app;
extern int network_player;
extern int link_packet_handler;
extern unsigned char packet_length;
extern int serial_transfer_wanted;
extern unsigned char serial_send_is_running;
struct block_18 { char bytes[18]; };
extern int notice_is_open();
extern int wait_for_network();
extern int give_up_on_packets();
extern int store_packet();
extern int log_network_text();
extern int send_file_over_serial();
extern int __fastcall read_serial_buffer(int, int, int, int);

char send_serial_packet(char kind)
{
    unsigned char start_mark;
    int question;
#pragma pack(push, 1)
    struct {
        char kind;
        char pad_1[1];
        int header_size;
        char pad_2[4];
        int flag;
        int data_size;
        char pad_3[2];
    } record_4;
#pragma pack(pop)
    int this_port;
    int the_count;

    this_port = *(int *)(link_app + 0x866);
    the_count = 0;
    if (serial_send_is_running != 0) {
        return 0;
    }
    question = (int)(outgoing_packet + 0x17);
    if (outgoing_packet_kind == 2 && (&outgoing_packet_kind)[3] == 3 && notice_is_open() == 0 && *(int *)(question + 0x10) == 0x75) {
        return 1;
    }
    serial_send_is_running = 1;
LAB_00508617:
    ;
    start_mark = 0xab;
    (*(int (__fastcall *)(int, int))*(int *)(this_port + 0x24))(this_port, start_mark);
    read_serial_buffer(this_port, (int)packet_buffer, 1, 0xc8);
    if ((unsigned int)*(int *)(this_port + 0x18) > 0) {
        *(char *)(packet_buffer + *(int *)(this_port + 0x18)) = 0;
    }
    if (*(unsigned char *)packet_buffer != 0x83) {
        if (*(unsigned char *)packet_buffer == 0xab) {
            log_network_text("Receipt says hello!");
        }
        the_count++;
        if (the_count > 3) {
            log_network_text(" Link Not Responding.");
            if (give_up_on_packets() != 0) {
                serial_send_is_running = 0;
                return 0;
            }
            store_packet();
            serial_send_is_running = 0;
            return 0;
        }
        else {
            log_network_text("Retry no ED_LISTEN.");
            goto LAB_00508617;
        }
    }
    (*(int (__fastcall *)(int, int, int))*(int *)(this_port + 0x58))(this_port, (int)outgoing_packet, packet_length);
    read_serial_buffer(this_port, (int)packet_buffer, 2, 0xc8);
    if ((unsigned int)*(int *)(this_port + 0x18) > 0) {
        *(char *)(packet_buffer + *(int *)(this_port + 0x18)) = 0;
    }
    if (*(unsigned char *)packet_buffer != 0x97) {
    LAB_0050873d:
        ;
        the_count++;
        if (the_count > 3) {
            log_network_text(" Link Not ReplyingXXX.");
            if (give_up_on_packets() != 0) {
                serial_send_is_running = 0;
                return 0;
            }
            store_packet();
            serial_send_is_running = 0;
            return 0;
        }
        log_network_text("Retry no ED_OK.");
        goto LAB_00508617;
    }
    if (*(unsigned char *)((char *)packet_buffer + 0x1) != kind) {
        log_network_text("Retry incorrect message reply value.");
        goto LAB_0050873d;
    }
    serial_send_is_running = 0;
    switch (outgoing_packet_kind) {
    case 1:
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        if (outgoing_packet_kind == 4) {
            wait_for_network(0x7d0);
            serial_transfer_wanted = 1;
            send_file_over_serial();
        }
        if (link_packet_handler != 0) {
            *(struct block_18 *)&record_4.kind = *(struct block_18 *)(outgoing_packet + 5);
            record_4.data_size = record_4.header_size;
            record_4.header_size = 0xc;
            record_4.kind = 1;
            if (network_player == 0) {
                record_4.flag = 1;
            }
            else {
                record_4.flag = 0;
            }
            (*(int (*)())link_packet_handler)((int)&record_4.kind, (int)(outgoing_packet + 5));
        }
        break;
    }
    return 1;
}
