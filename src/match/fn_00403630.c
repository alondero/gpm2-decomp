// MATCH: exact
// Oracle function at virtual address 0x00403630.

extern int mouse_x;
extern int mouse_y;

char FUN_00403630(int param_1, int param_2, int param_3, int param_4)
{
    if (param_1 > (mouse_x + 0)) {
        return 0;
    }
    if (param_3 < (mouse_x + 0)) {
        return 0;
    }
    if (mouse_y < (param_2 + 0)) {
        return 0;
    }
    if (mouse_y > (param_4 + 0)) {
        return 0;
    }
    return 1;
}
