// MATCH: exact
// Oracle function at virtual address 0x004f4b10.

int close_window();

void pass_on_close_window(int window)
{
    close_window(window);
}
