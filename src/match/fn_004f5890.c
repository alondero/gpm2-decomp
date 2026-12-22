// MATCH: exact
// Oracle function at virtual address 0x004f5890.

int FUN_004f5810();
int find_window();

int window_is_open(int kind)
{
    return FUN_004f5810(find_window(kind));
}
