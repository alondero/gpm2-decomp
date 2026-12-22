// MATCH: exact
// Oracle function at virtual address 0x00504c20.

extern char kept_packet_is_used[];

int find_free_packet_place()
{
    int count;

    count = 0;
    while (*(int *)&kept_packet_is_used[count * 50] == 1 && count < 5) {
        count++;
    }
    if (count >= 5) {
        return -1;
    } else {
        return count;
    }
}
