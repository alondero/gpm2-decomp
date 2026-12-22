// MATCH: exact
// Oracle function at virtual address 0x00509780.

#define WIN32_LEAN_AND_MEAN
#define memmove memmove_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memmove
#undef sprintf

extern int unused_0;
extern unsigned char DAT_0053ecd0;
extern unsigned char DAT_00541ea8;
extern char has_baton;
extern int packet_count;
extern unsigned char packet_length;
extern char s_BATON_BACK___message_sent_for_im_0071bdc4[];
extern char s_Stored_Packets_Sent_0071bdb0[];
extern char s_packet_bin____d_0071be18[];
extern char s_packet_bin____d__done__d_0071bdfc[];
char send_serial_packet(char kind);
int write_link_packet(unsigned char kind, int size);
int log_network_text(LPARAM lparam);
int memmove();
int sprintf();

void send_stored_packets(void)
{
    char the_final_text[100];
    char tag_4;
    int packet_index_9;
    char done_text_3[100];
    unsigned char *out_4;
    unsigned char *packet_2;
    int the_copy_index;

    if (packet_count < 1) {
        goto queue_done;
    }
    {
        log_network_text(s_Stored_Packets_Sent_0071bdb0);
        packet_index_9 = 0;
        do {
            out_4 = &DAT_00541ea8;
            packet_2 = &DAT_0053ecd0 + packet_index_9 * 0x7f;
            packet_length = *packet_2;
            tag_4 = packet_2[4];
            for (the_copy_index = 0; the_copy_index < (int)(unsigned int)packet_length; the_copy_index = the_copy_index + 1) {
                *out_4 = *packet_2;
                packet_2 = packet_2 + 1;
                out_4 = out_4 + 1;
            }
            *out_4 = 0;
            if (send_serial_packet(tag_4) == 0) {
                for (the_copy_index = 0; the_copy_index < packet_count - packet_index_9; the_copy_index = the_copy_index + 1) {
                    memmove(&DAT_0053ecd0 + the_copy_index * 0x7f, &DAT_0053ecd0 + (packet_index_9 + the_copy_index) * 0x7f, 0x7f);
                }
                if ((packet_count -= packet_index_9) < 0) {
                    packet_count = 0;
                }
                if (has_baton == 1) {
                    write_link_packet(1, 0);
                    log_network_text(s_BATON_BACK___message_sent_for_im_0071bdc4);
                }
                sprintf(done_text_3, s_packet_bin____d__done__d_0071bdfc, packet_count, packet_index_9);
                log_network_text(done_text_3);
                return;
            }
            packet_index_9 = packet_index_9 + 1;
        } while (packet_index_9 < packet_count);
        packet_count = 0;
        sprintf(the_final_text, s_packet_bin____d_0071be18, packet_count);
        log_network_text(the_final_text);
    }
queue_done:
    ;
}
