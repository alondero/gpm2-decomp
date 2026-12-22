// MATCH: exact
// Oracle function at virtual address 0x005094f0.

#define WIN32_LEAN_AND_MEAN
#define memcmp memcmp_hidden
#define memmove memmove_hidden
#include <windows.h>
#undef memcmp
#undef memmove

extern unsigned char DAT_0053ecd0;
extern unsigned char DAT_0053ecd4;
extern unsigned char DAT_0053ecd5;
extern unsigned char DAT_0053ecd7;
extern unsigned char DAT_00541ea8;
extern unsigned char DAT_00541eac;
extern unsigned char DAT_00541ead;
extern int packet_count;
extern unsigned char packet_length;
extern unsigned char race_speed;
extern unsigned char session_type;
extern char s_Duplicate_FAST_packet__replaced_0071bd18[];
extern char s_Duplicate_SPEECH_packet__replace_0071bd38[];
extern char s_Duplicate_Stored_Packet_Prevente_0071bd5c[];
extern char s_Store_Packet_0071bd80[];
extern char s_str_0071bd90[];
extern char s_str_0071bda0[];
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

    if ((DAT_00541eac == 1) || (DAT_00541eac == 7)) {
    }
    else {
        if (0 < packet_count) {
            f.source = &DAT_00541ea8;
            for (f.counter = 0; f.counter < packet_count; f.counter = f.counter + 1) {
                f.packet = &DAT_0053ecd0 + f.counter * 0x7f;
                if (DAT_00541eac == 3) {
                }
                else {
                    if (DAT_00541eac == 6) {
                        if (((char)(&DAT_0053ecd4)[f.counter * 0x7f] == 6) &&
                            ((int)(char)(&DAT_0053ecd5)[f.counter * 0x7f] == (unsigned int)(unsigned char)DAT_00541ead)) {
                            memmove(&DAT_0053ecd0 + f.counter * 0x7f, &DAT_00541ea8, 0x7f);
                            log_network_text(s_Duplicate_FAST_packet__replaced_0071bd18);
                            return;
                        }
                    }
                    else if ((DAT_00541eac == 2) &&
                        (*(char *)((int)&DAT_0053ecd7 + f.counter * 0x7f) == 'R')) {
                        memmove(&DAT_0053ecd0 + f.counter * 0x7f, &DAT_00541ea8, 0x7f);
                        log_network_text(s_Duplicate_SPEECH_packet__replace_0071bd38);
                    }
                }
                if (memcmp(f.packet, f.source, (unsigned int)packet_length) == 0) {
                    log_network_text(s_Duplicate_Stored_Packet_Prevente_0071bd5c);
                    return;
                }
            }
        }
        log_network_text(s_Store_Packet_0071bd80);
        f.source = &DAT_00541ea8;
        f.packet = &DAT_0053ecd0 + packet_count * 0x7f;
        for (f.counter = 0; f.counter < (int)(unsigned int)packet_length; f.counter = f.counter + 1) {
            *f.packet = *f.source;
            f.source = f.source + 1;
            f.packet = f.packet + 1;
        }
        *f.source = 0;
        packet_count = packet_count + 1;
        if (0x14 < packet_count) {
            log_network_text(s_str_0071bd90);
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
            log_network_text(s_str_0071bda0);
            packet_count = 0;
        }
    packet_function_end:
        ;
    }
}
