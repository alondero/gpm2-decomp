// MATCH: exact
// Oracle function at virtual address 0x005094f0.

#define WIN32_LEAN_AND_MEAN
#define memcmp memcmp_hidden
#define memmove memmove_hidden
#include <windows.h>
#undef memcmp
#undef memmove

extern unsigned char stored_packets;
extern unsigned char DAT_0053ecd4;
extern unsigned char DAT_0053ecd5;
extern unsigned char DAT_0053ecd7;
extern unsigned char outgoing_packet;
extern unsigned char outgoing_packet_kind;
extern unsigned char DAT_00541ead;
extern int packet_count;
extern unsigned char packet_length;
extern unsigned char race_speed;
extern unsigned char session_type;
int update_race_panel(unsigned int mask, unsigned int now);
int log_network_text(LPARAM lparam);
int cull_packets(void);
int memcmp();
int memmove();

void store_packet(void)
{
    struct frame {
        int counter;
        unsigned char *source;
        unsigned char *packet;
    } f;

    if ((outgoing_packet_kind == 1) || (outgoing_packet_kind == 7)) {
    }
    else {
        if (0 < packet_count) {
            f.source = &outgoing_packet;
            for (f.counter = 0; f.counter < packet_count; f.counter = f.counter + 1) {
                f.packet = &stored_packets + f.counter * 0x7f;
                if (outgoing_packet_kind == 3) {
                }
                else {
                    if (outgoing_packet_kind == 6) {
                        if (((char)(&DAT_0053ecd4)[f.counter * 0x7f] == 6) &&
                            ((int)(char)(&DAT_0053ecd5)[f.counter * 0x7f] == (unsigned int)(unsigned char)DAT_00541ead)) {
                            memmove(&stored_packets + f.counter * 0x7f, &outgoing_packet, 0x7f);
                            log_network_text("Duplicate FAST packet, replaced");
                            return;
                        }
                    }
                    else if ((outgoing_packet_kind == 2) &&
                        (*(char *)((int)&DAT_0053ecd7 + f.counter * 0x7f) == 'R')) {
                        memmove(&stored_packets + f.counter * 0x7f, &outgoing_packet, 0x7f);
                        log_network_text("Duplicate SPEECH packet, replaced");
                    }
                }
                if (memcmp(f.packet, f.source, (unsigned int)packet_length) == 0) {
                    log_network_text("Duplicate Stored Packet Prevented");
                    return;
                }
            }
        }
        log_network_text("Store Packet");
        f.source = &outgoing_packet;
        f.packet = &stored_packets + packet_count * 0x7f;
        for (f.counter = 0; f.counter < (int)(unsigned int)packet_length; f.counter = f.counter + 1) {
            *f.packet = *f.source;
            f.source = f.source + 1;
            f.packet = f.packet + 1;
        }
        *f.source = 0;
        packet_count = packet_count + 1;
        if (0x14 < packet_count) {
            log_network_text("Packet Bin > 20");
            if (0x14 < packet_count) {
                cull_packets();
            }
            if (99 < packet_count) {
                packet_count = 99;
            }
            if (session_type != 0) {
                race_speed = 8;
                update_race_panel(0x20, 1);
            }
        }
        if (0x1e < packet_count) {
            log_network_text("Packet Bin > 30");
            packet_count = 0;
        }
    packet_function_end:
        ;
    }
}
