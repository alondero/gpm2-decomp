// MATCH: exact
// Oracle function at virtual address 0x0044d670.

int show_area();

void refresh_area(int x, int y, int width, int height)
{
    show_area(x, y, width, height);
}
