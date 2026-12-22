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
int log_network_text(LPARAM param_1);
int memmove();
int sprintf();

void FUN_00509780(void)
{
    struct {
        char final_text[100];
        char done_text[100];
        int copy_index;
        char tag;
        char pad[3];
        unsigned char *out;
        unsigned char *packet;
        int packet_index;
    } f;

    if (DAT_0057b294 < 1) {
        goto queue_done;
    }
    {
        log_network_text(s_Stored_Packets_Sent_0071bdb0);
        f.packet_index = 0;
        do {
            f.out = &DAT_00541ea8;
            f.packet = &DAT_0053ecd0 + f.packet_index * 0x7f;
            DAT_0057b2fe = *f.packet;
            f.tag = f.packet[4];
            for (f.copy_index = 0; f.copy_index < (int)(unsigned int)DAT_0057b2fe; f.copy_index = f.copy_index + 1) {
                *f.out = *f.packet;
                f.packet = f.packet + 1;
                f.out = f.out + 1;
            }
            *f.out = 0;
            if (FUN_00508590(f.tag) == 0) {
                for (f.copy_index = 0; f.copy_index < DAT_0057b294 - f.packet_index; f.copy_index = f.copy_index + 1) {
                    memmove(&DAT_0053ecd0 + f.copy_index * 0x7f, &DAT_0053ecd0 + (f.packet_index + f.copy_index) * 0x7f, 0x7f);
                }
                if ((DAT_0057b294 -= f.packet_index) < 0) {
                    DAT_0057b294 = 0;
                }
                if (DAT_0054e7fa == 1) {
                    FUN_00509060(1, 0);
                    log_network_text(s_BATON_BACK___message_sent_for_im_0071bdc4);
                }
                sprintf(f.done_text, s_packet_bin____d__done__d_0071bdfc, DAT_0057b294, f.packet_index);
                log_network_text(f.done_text);
                return;
            }
            f.packet_index = f.packet_index + 1;
        } while (f.packet_index < DAT_0057b294);
        DAT_0057b294 = 0;
        sprintf(f.final_text, s_packet_bin____d_0071be18, DAT_0057b294);
        log_network_text(f.final_text);
    }
queue_done:
    ;
}
