// MATCH: exact
// Oracle function at virtual address 0x004f8ab0.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern char window_places[];
extern int window_place_count;
extern int memcpy();

int remember_window_place(int kind, int buffer)
{
    int the_result;
    int i;

    the_result = window_place_count;
    for (i = 0; window_place_count > i; i++) {
        if (*(int *)(window_places + i * 0x14) == kind) {
            the_result = i;
            break;
        }
    }
    *(int *)(window_places + the_result * 0x14) = kind;
    memcpy((int)(window_places + the_result * 0x14 + 4), buffer, 0x10);
    if (window_place_count == the_result) {
        window_place_count++;
        if (window_place_count == 7) {
            window_place_count = 0;
        }
    }
    return the_result;
}
