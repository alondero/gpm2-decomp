// MATCH: exact
// Oracle function at virtual address 0x004f7450.

int find_window();
void paint_window();

void FUN_004f7450()
{
    paint_window(find_window(3), 0, 0, 0x13a, 0xe6, 0);
}
