// MATCH: exact
// Oracle function at virtual address 0x004f4b30.

int close_window(int window);

void close_windows(void)
{
    int window;

    for (window = 0; window < 7; window = window + 1) {
        close_window(window);
    }
}
