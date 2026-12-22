// MATCH: exact
// Oracle function at virtual address 0x004f54e0.

int redraw_window();

void pass_on_redraw_window(int window)
{
    redraw_window(window);
}
