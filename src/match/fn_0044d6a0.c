// MATCH: exact
// Oracle function at virtual address 0x0044d6a0.

int show_window_area();

void show_area(int x, int y, int width, int height)
{
    show_window_area(x, y, width, height);
}
