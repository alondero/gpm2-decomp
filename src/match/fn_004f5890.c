// MATCH: exact
// Oracle function at virtual address 0x004f5890.

int window_in_use();
int find_window();

int window_is_open(int kind)
{
    return window_in_use(find_window(kind));
}
