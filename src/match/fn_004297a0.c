// MATCH: exact
// Oracle function at virtual address 0x004297a0.

#include "driver.h"
#include "team.h"

extern unsigned int network_mode;
extern unsigned char page_text;
extern unsigned char offered_driver;
extern unsigned int replaced_driver;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int atoi();
int atol();
int memcpy();

void sign_next_contract(void)
{
    struct {
        char *record;
        int second;
    } packet_2;
    int this_first;
    struct {
        char packet[2];
        char copy[54];
    } the_packet;

    this_first = (unsigned int)drivers[replaced_driver].team;
    packet_2.second = (unsigned int)drivers[replaced_driver].seat;
    packet_2.record = &teams[this_first].contracts[packet_2.second + 4];
    packet_2.record[0x30] = 1;
    *packet_2.record = offered_driver;
    packet_2.record[6] = (char)atoi(&page_text + 100);
    *(long *)(packet_2.record + 2) = atol(&page_text + 0x32);
    *(long *)(packet_2.record + 8) = atol(&page_text + 0x96);
    *(long *)(packet_2.record + 0xc) = atol(&page_text + 200);
    *(unsigned short *)(packet_2.record + 0x32) = (unsigned short)drivers[replaced_driver].contract_races_left;
    if (network_mode != 0) {
        memcpy(the_packet.copy, packet_2.record, 0x34);
        the_packet.packet[0] = (char)this_first;
        the_packet.packet[1] = (char)(packet_2.second + 4);
        send_packet(0x4a, 0, 0xfe, 0, the_packet.packet, 0x36);
    }
}
