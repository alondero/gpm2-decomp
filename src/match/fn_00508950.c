// MATCH: exact
// Oracle function at virtual address 0x00508950.

extern int unused_0;
extern char app_title[];
extern char incoming_packet[];
extern char incoming_packet_data[];
extern char packet_buffer[];
extern char has_baton;
extern char serial_input[];
extern char file_being_sent[];
extern char incoming_blocks[];
extern char packet_reply[];
extern int link_app;
extern char network_player[];
extern int link_packet_handler;
extern int ticks_without_baton;
extern char difficulty_choice;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int link_is_blocked;
extern int batons_received;
extern int connecting_ticks;
extern int connection_check_ticks;
struct block_32 { char bytes[32]; };
extern int show_message();
extern int send_packet();
extern int link_event();
extern int close_notice();
extern int write_link_packet();
extern int set_baton_times();
extern int send_stored_packets();
extern int log_network_text();
extern int receive_file_over_serial();
extern int __fastcall read_serial_buffer(int, int, int, int);
extern int __fastcall write_serial_buffer(int, int, int, int);
extern int __fastcall block_checksum(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();

void read_serial_link(void)
{
    int local_8;
    int local_9;
    int this_size;
    int local_2;
    int local_13;
    int i;
    int local_12;
    int local_1;
    int received;
    int text_6;
#pragma pack(push, 1)
    struct {
        char local_28[2];
        int local_26;
        int local_22;
        char pad_2[10];
    } the_record;
#pragma pack(pop)
    struct {
        char data;
        char difficulty_choice;
        char pad_1[2];
    } this_packet;
    int this_port;
    int local_14;

    this_port = *(int *)(link_app + 0x866);
    local_2 = 0;
    local_13 = 0;
    local_12 = 0;
    this_size = 0;
    local_14 = 0;
    do {
        (*(int (__fastcall *)(int, int))*(int *)(this_port + 0x24))(this_port, 0x83);
        received = read_serial_buffer(this_port, (int)serial_input, 5, 0xc8);
    } while (*(unsigned char *)serial_input == 0xab && ++local_14 < 0xa);
LAB_005089ce:
    ;
    if (received != 0) {
        log_network_text("Didn't read 5 bytes for header.");
        local_1 = 0;
        local_14 = 0;
        do {
            memcpy((int)(packet_buffer + local_1), (int)serial_input, *(int *)(this_port + 0x18));
            local_1 = (int)((unsigned int)(*(int *)(this_port + 0x18)) + local_1);
            if (local_1 < 5) {
                received = read_serial_buffer(this_port, (int)serial_input, 5 - local_1, 0xc8);
            }
        } while (local_1 < 5 && ++local_14 < 0xa);
    LAB_00508a5b:
        ;
        if (local_1 != 5) {
            log_network_text("Could not read 5 byte with retries, exiting...");
            return;
        }
    }
    else {
        memcpy((int)packet_buffer, (int)serial_input, 5);
    }
    if ((unsigned int)*(int *)(this_port + 0x18) > 0) {
        this_size = *(char *)packet_buffer;
        local_13 = *(unsigned char *)((char *)packet_buffer + 0x1);
        local_12 = *(unsigned char *)((char *)packet_buffer + 0x2);
        local_8 = packet_buffer[3];
        local_9 = packet_buffer[4];
        if (this_size > 5) {
            this_size -= 5;
        }
        if ((unsigned int)this_size > 0x500) {
        }
        else {
            received = read_serial_buffer(this_port, (int)serial_input, this_size, 0xc8);
            if (received != 0) {
                log_network_text("Didn't read size bytes in body.");
                local_1 = 0;
                local_14 = 0;
                do {
                    memcpy((int)(packet_buffer + local_1), (int)serial_input, *(int *)(this_port + 0x18));
                    local_1 = (int)((unsigned int)(*(int *)(this_port + 0x18)) + local_1);
                    if (this_size > local_1) {
                        received = read_serial_buffer(this_port, (int)serial_input, this_size - local_1, 0xc8);
                    }
                } while (this_size > local_1 && ++local_14 < 0xa);
            LAB_00508b97:
                ;
                if (this_size != local_1) {
                    log_network_text("Could not read the msg body with retries, exiting...");
                    return;
                }
            }
            else {
                memcpy((int)packet_buffer, (int)serial_input, this_size);
            }
            if ((unsigned int)*(int *)(this_port + 0x18) > 0) {
                *(char *)(packet_buffer + *(int *)(this_port + 0x18)) = 0;
            }
            local_13 <<= 8;
            local_12 &= 0xff;
            local_13 += local_12;
            *(char *)incoming_packet = this_size + 5;
            incoming_packet[1] = 0;
            incoming_packet[2] = 0;
            incoming_packet[3] = (char)local_8;
            incoming_packet[4] = (char)local_9;
            if (this_size < 1) {
                *(char *)packet_reply = 0xa1;
                write_serial_buffer(this_port, (int)packet_reply, 2, 0xc8);
                log_network_text("Error in Size.");
            }
            else {
                for (i = 0; i < this_size; i++) {
                    *(char *)(incoming_packet_data + i) = *(char *)(packet_buffer + i);
                }
                local_2 = block_checksum(this_size + 5, 0, (int)incoming_packet) & 0xffff;
                if (local_13 != local_2) {
                    *(char *)packet_reply = 0xa1;
                    write_serial_buffer(this_port, (int)packet_reply, 2, 0xc8);
                    log_network_text("Error in Send.");
                }
                else {
                    *(char *)packet_reply = 0x97;
                    packet_reply[1] = (char)local_9;
                    write_serial_buffer(this_port, (int)packet_reply, 2, 0xc8);
                    switch (local_9) {
                    case 7:
                        if (*(int *)network_player != 0) {
                            ticks_without_baton = 0;
                            has_baton = 1;
                            write_link_packet(1, 0);
                            return;
                        }
                    case 1:
                        log_network_text("Baton = YES");
                        ticks_without_baton = 0;
                        has_baton = 1;
                        if (batons_received > 0) {
                            batons_received++;
                            if (batons_received > 5 && connection_check_ticks == 0) {
                                batons_received = 0;
                                connecting_ticks = 0;
                                connection_check_ticks = 0;
                                close_notice();
                                LoadStringA(app_instance, 0x3b63, (int)text_buffer, 0xff);
                                text_6 = (int)text_buffer;
                                show_message(main_window, text_6, app_title, 0);
                                link_is_blocked = 1;
                                set_baton_times(0x64, 0x64);
                                if (*(int *)network_player != 0) {
                                    this_packet.data = *(char *)network_player;
                                    this_packet.difficulty_choice = difficulty_choice;
                                    send_packet(0x72, 0, 0xfc, 0, (int)&this_packet.data, 2);
                                }
                            }
                            else {
                                if (batons_received == 2 && *(int *)network_player == 0) {
                                    write_link_packet(0xa, 0);
                                }
                            }
                        }
                        send_stored_packets();
                        return;
                    case 0xa:
                        if (*(int *)network_player == 0) {
                            connection_check_ticks = 1;
                            return;
                        }
                        return;
                    case 4:
                        log_network_text("In M_ZMODEM_REC");
                        *(struct block_32 *)file_being_sent = *(struct block_32 *)((char *)&incoming_packet[1] + 4);
                        receive_file_over_serial();
                        return;
                    case 2:
                        link_event((int)(incoming_packet + 5), (int)(incoming_packet + 0x17));
                        return;
                    case 3:
                        if (local_8 == 0x63) {
                            log_network_text("In M_SPLIT_MESSAGE_END");
                            link_event((int)incoming_blocks, (int)(incoming_blocks + 0x12));
                        }
                        else {
                            log_network_text("In M_SPLIT_MESSAGE");
                            memcpy((int)(incoming_blocks + local_8 * 0x78), (int)(incoming_packet + 5), 0x78);
                        }
                        return;
                    case 5:
                    case 6:
                        if (this_size > 0x78) {
                            this_size = 0x78;
                        }
                        the_record.local_26 = *(unsigned char *)incoming_packet_data;
                        the_record.local_22 = this_size - 1;
                        (*(int (*)())link_packet_handler)((int)the_record.local_28, (int)(incoming_packet + 6));
                        return;
                    }
                }
            }
        }
    }
}
