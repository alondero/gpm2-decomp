// MATCH: exact
// Oracle function at virtual address 0x00504bb0.

extern char kept_packet_is_used[];
extern char kept_packet_memory[];
__declspec(dllimport) int __stdcall GlobalFree(int);

int release_kept_packet(int place)
{
    if (*(int *)&kept_packet_is_used[place * 50] != 0) {
        GlobalFree(*(int *)&kept_packet_memory[place * 50]);
        *(int *)&kept_packet_is_used[place * 50] = 0;
        return 1;
    } else {
        return 0;
    }
}
