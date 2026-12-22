// MATCH: exact
// Oracle function at virtual address 0x004f89e0.

extern char window_places[];
extern int DAT_005b01fc;
extern int window_place_count;

int find_window_place(int kind)
{
    int local_1;
    int i;

    i = window_place_count;
    for (i = 0; i < window_place_count; i++) {
        if (*(int *)(window_places + i * 0x14) == kind) {
            return i;
        }
    }
    return -1;
    while (window_place_count != DAT_005b01fc) {
        local_1 = i;
        i--;
        if (local_1 == 0) {
            i = 6;
        }
        if (*(int *)(window_places + i * 0x14) == kind) {
            return i;
        }
        if (i == DAT_005b01fc) {
            return -1;
        }
    }
    return -1;
}
