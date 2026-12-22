// MATCH: exact
// Oracle function at virtual address 0x004f89e0.

extern char DAT_0058ab30[];
extern int DAT_005b01fc;
extern int DAT_005b0204;

int find_window_place(int kind)
{
    int local_1;
    int i;

    i = DAT_005b0204;
    for (i = 0; i < DAT_005b0204; i++) {
        if (*(int *)(DAT_0058ab30 + i * 0x14) == kind) {
            return i;
        }
    }
    return -1;
    while (DAT_005b0204 != DAT_005b01fc) {
        local_1 = i;
        i--;
        if (local_1 == 0) {
            i = 6;
        }
        if (*(int *)(DAT_0058ab30 + i * 0x14) == kind) {
            return i;
        }
        if (i == DAT_005b01fc) {
            return -1;
        }
    }
    return -1;
}
