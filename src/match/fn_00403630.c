// MATCH: exact
// Oracle function at virtual address 0x00403630.

extern int mouse_x;
extern int mouse_y;

char mouse_is_inside(int left, int top, int right, int bottom)
{
    if (left > (mouse_x + 0)) {
        return 0;
    }
    if (right < (mouse_x + 0)) {
        return 0;
    }
    if (mouse_y < (top + 0)) {
        return 0;
    }
    if (mouse_y > (bottom + 0)) {
        return 0;
    }
    return 1;
}
