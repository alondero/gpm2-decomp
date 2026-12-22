// MATCH: exact
// Oracle function at virtual address 0x004297a0.

#include "driver.h"
#include "team.h"

extern unsigned int network_mode;
extern unsigned char page_text;
extern unsigned char DAT_006b7424;
extern unsigned int DAT_006b7568;
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int atoi();
int atol();
int memcpy();

void FUN_004297a0(void)
{
    struct {
        char packet[2];
        char copy[54];
        int first;
        char *record;
        int second;
    } frame;

    frame.first = (unsigned int)drivers[DAT_006b7568].team;
    frame.second = (unsigned int)drivers[DAT_006b7568].seat;
    frame.record = &teams[frame.first].contracts[frame.second + 4];
    frame.record[0x30] = 1;
    *frame.record = DAT_006b7424;
    frame.record[6] = (char)atoi(&page_text + 100);
    *(long *)(frame.record + 2) = atol(&page_text + 0x32);
    *(long *)(frame.record + 8) = atol(&page_text + 0x96);
    *(long *)(frame.record + 0xc) = atol(&page_text + 200);
    *(unsigned short *)(frame.record + 0x32) = (unsigned short)drivers[DAT_006b7568].contract_races_left;
    if (network_mode != 0) {
        memcpy(frame.copy, frame.record, 0x34);
        frame.packet[0] = (char)frame.first;
        frame.packet[1] = (char)(frame.second + 4);
        send_packet(0x4a, 0, 0xfe, 0, frame.packet, 0x36);
    }
}
