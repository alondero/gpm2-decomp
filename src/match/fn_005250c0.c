// MATCH: exact
// Oracle function at virtual address 0x005250c0.

int push_window();
int pop_window();
int draw_editor_positions();

void refresh_editor_positions(int redraw)
{
    push_window(1);
    draw_editor_positions(redraw);
    pop_window();
}
