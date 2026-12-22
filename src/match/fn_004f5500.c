// MATCH: exact
// Oracle function at virtual address 0x004f5500.

int redraw_window(int window);

void FUN_004f5500(void)
{
    int window;

    for (window = 1; window < 7; window = window + 1) {
        redraw_window(window);
    }
}
