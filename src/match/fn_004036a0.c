// MATCH: exact
// Oracle function at virtual address 0x004036a0.

extern int mouse_x;
extern int mouse_y;

char mouse_is_in_tile(int x, int y)
{
    if (x > (mouse_x + 0)) {
        return 0;
    }
    if (x + 0x20 < mouse_x) {
        return 0;
    }
    if (mouse_y < y) {
        return 0;
    }
    if (y + 0x20 < mouse_y) {
        return 0;
    }
    return 1;
}
