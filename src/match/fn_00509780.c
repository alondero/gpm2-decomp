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
extern char DAT_0054e7fa;
extern int DAT_0057b294;
extern unsigned char DAT_0057b2fe;
extern char s_BATON_BACK___message_sent_for_im_0071bdc4[];
extern char s_Stored_Packets_Sent_0071bdb0[];
extern char s_packet_bin____d_0071be18[];
extern char s_packet_bin____d__done__d_0071bdfc[];
char FUN_00508590(char param_1);
int FUN_00509060(unsigned char param_1, int param_2);
int log_network_text(LPARAM lparam);
int memmove();
int sprintf();

void FUN_00509780(void)
{
    char the_final_text[100];
    char tag_4;
    int packet_index_9;
    char done_text_3[100];
    unsigned char *out_4;
    unsigned char *packet_2;
    int the_copy_index;

    if (DAT_0057b294 < 1) {
        goto queue_done;
    }
    {
        log_network_text(s_Stored_Packets_Sent_0071bdb0);
        packet_index_9 = 0;
        do {
            out_4 = &DAT_00541ea8;
            packet_2 = &DAT_0053ecd0 + packet_index_9 * 0x7f;
            DAT_0057b2fe = *packet_2;
            tag_4 = packet_2[4];
            for (the_copy_index = 0; the_copy_index < (int)(unsigned int)DAT_0057b2fe; the_copy_index = the_copy_index + 1) {
                *out_4 = *packet_2;
                packet_2 = packet_2 + 1;
                out_4 = out_4 + 1;
            }
            *out_4 = 0;
            if (FUN_00508590(tag_4) == 0) {
                for (the_copy_index = 0; the_copy_index < DAT_0057b294 - packet_index_9; the_copy_index = the_copy_index + 1) {
                    memmove(&DAT_0053ecd0 + the_copy_index * 0x7f, &DAT_0053ecd0 + (packet_index_9 + the_copy_index) * 0x7f, 0x7f);
                }
                if ((DAT_0057b294 -= packet_index_9) < 0) {
                    DAT_0057b294 = 0;
                }
                if (DAT_0054e7fa == 1) {
                    FUN_00509060(1, 0);
                    log_network_text(s_BATON_BACK___message_sent_for_im_0071bdc4);
                }
                sprintf(done_text_3, s_packet_bin____d__done__d_0071bdfc, DAT_0057b294, packet_index_9);
                log_network_text(done_text_3);
                return;
            }
            packet_index_9 = packet_index_9 + 1;
        } while (packet_index_9 < DAT_0057b294);
        DAT_0057b294 = 0;
        sprintf(the_final_text, s_packet_bin____d_0071be18, DAT_0057b294);
        log_network_text(the_final_text);
    }
queue_done:
    ;
}
