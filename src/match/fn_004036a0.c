// MATCH: exact
// Oracle function at virtual address 0x004036a0.

extern int mouse_x;
extern int mouse_y;

char mouse_is_in_tile(int param_1, int param_2)
{
    if (param_1 > (mouse_x + 0)) {
        return 0;
    }
    if (param_1 + 0x20 < mouse_x) {
        return 0;
    }
    if (mouse_y < (param_2 + 0)) {
        return 0;
    }
    if (param_2 + 0x20 < mouse_y) {
        return 0;
    }
    return 1;
}
