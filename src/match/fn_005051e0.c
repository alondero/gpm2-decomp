// MATCH: exact
// Oracle function at virtual address 0x005051e0.

extern int chat_window;

int chat_window_is_open()
{
    if (chat_window != 0) {
        return 1;
    } else {
        return 0;
    }
}
