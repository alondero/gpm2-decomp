// MATCH: exact
// Oracle function at virtual address 0x00504c20.

#include "kept_packet.h"

int find_free_packet_place()
{
    int count;

    count = 0;
    while (kept_packets[count].is_used == 1 && count < 5) {
        count++;
    }
    if (count >= 5) {
        return -1;
    } else {
        return count;
    }
}
