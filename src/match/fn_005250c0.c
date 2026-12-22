// MATCH: exact
// Oracle function at virtual address 0x005250c0.

int push_window();
int pop_window();
int FUN_005250f0();

void FUN_005250c0(int redraw)
{
    push_window(1);
    FUN_005250f0(redraw);
    pop_window();
}
