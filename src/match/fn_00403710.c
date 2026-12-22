// MATCH: exact
// Oracle function at virtual address 0x00403710.

extern int DAT_006be6e4;

int points_are_close(int x, int y, int other_x, int other_y, int distance)
{
    if (other_x < x) {
        x -= other_x;
    } else {
        x = other_x - x;
    }
    if (other_y < (y + 0)) {
        y -= other_y;
    } else {
        y = other_y - y;
    }
    DAT_006be6e4 = x;
    if (y > x) {
        DAT_006be6e4 = y;
    }
    if (distance < (x + 0)) {
        return 0;
    }
    if (distance < (y + 0)) {
        return 0;
    }
    return 1;
}
