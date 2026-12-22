// MATCH: exact
// Oracle function at virtual address 0x00508590.

extern char outgoing_packet[];
extern unsigned char outgoing_packet_kind;
extern unsigned char DAT_00541eaf;
extern char packet_buffer[];
extern unsigned char DAT_00542311;
extern int link_app;
extern int network_player;
extern int link_packet_handler;
extern unsigned char packet_length;
extern int serial_transfer_wanted;
extern unsigned char DAT_0071b9e4;
struct block_18 { char bytes[18]; };
extern int notice_is_open();
extern int wait_for_network();
extern int FUN_005088d0();
extern int store_packet();
extern int log_network_text();
extern int send_file_over_serial();
extern int __fastcall FUN_0053a060(int, int, int, int);

char send_serial_packet(char kind)
{
#pragma pack(push, 1)
    struct {
        char local_24;
        char pad_1[1];
        int local_22;
        char pad_2[4];
        int local_1a;
        int local_16;
        char pad_3[2];
        int count;
        int local_c;
        unsigned char local_8;
        char pad_4[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = *(int *)(link_app + 0x866);
    _f.count = 0;
    if (DAT_0071b9e4 != 0) {
        return 0;
    }
    _f.local_4 = (int)(outgoing_packet + 0x17);
    if (outgoing_packet_kind == 2 && DAT_00541eaf == 3 && notice_is_open() == 0 && *(int *)(_f.local_4 + 0x10) == 0x75) {
        return 1;
    }
    DAT_0071b9e4 = 1;
LAB_00508617:
    ;
    _f.local_8 = 0xab;
    (*(int (__fastcall *)(int, int))*(int *)(_f.local_c + 0x24))(_f.local_c, _f.local_8);
    FUN_0053a060(_f.local_c, (int)packet_buffer, 1, 0xc8);
    if ((unsigned int)*(int *)(_f.local_c + 0x18) > 0) {
        *(char *)(packet_buffer + *(int *)(_f.local_c + 0x18)) = 0;
    }
    if (*(unsigned char *)packet_buffer != 0x83) {
        if (*(unsigned char *)packet_buffer == 0xab) {
            log_network_text("Receipt says hello!");
        }
        _f.count++;
        if (_f.count > 3) {
            log_network_text(" Link Not Responding.");
            if (FUN_005088d0() != 0) {
                DAT_0071b9e4 = 0;
                return 0;
            }
            store_packet();
            DAT_0071b9e4 = 0;
            return 0;
        }
        else {
            log_network_text("Retry no ED_LISTEN.");
            goto LAB_00508617;
        }
    }
    (*(int (__fastcall *)(int, int, int))*(int *)(_f.local_c + 0x58))(_f.local_c, (int)outgoing_packet, packet_length);
    FUN_0053a060(_f.local_c, (int)packet_buffer, 2, 0xc8);
    if ((unsigned int)*(int *)(_f.local_c + 0x18) > 0) {
        *(char *)(packet_buffer + *(int *)(_f.local_c + 0x18)) = 0;
    }
    if (*(unsigned char *)packet_buffer != 0x97) {
    LAB_0050873d:
        ;
        _f.count++;
        if (_f.count > 3) {
            log_network_text(" Link Not ReplyingXXX.");
            if (FUN_005088d0() != 0) {
                DAT_0071b9e4 = 0;
                return 0;
            }
            store_packet();
            DAT_0071b9e4 = 0;
            return 0;
        }
        log_network_text("Retry no ED_OK.");
        goto LAB_00508617;
    }
    if (DAT_00542311 != kind) {
        log_network_text("Retry incorrect message reply value.");
        goto LAB_0050873d;
    }
    DAT_0071b9e4 = 0;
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
            *(struct block_18 *)&_f.local_24 = *(struct block_18 *)(outgoing_packet + 5);
            _f.local_16 = _f.local_22;
            _f.local_22 = 0xc;
            _f.local_24 = 1;
            if (network_player == 0) {
                _f.local_1a = 1;
            }
            else {
                _f.local_1a = 0;
            }
            (*(int (*)())link_packet_handler)((int)&_f.local_24, (int)(outgoing_packet + 5));
        }
        break;
    }
    return 1;
}
