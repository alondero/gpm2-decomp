// MATCH: exact
// Oracle function at virtual address 0x00473050.

int toggle_control();
int set_controls_on();

void choose_one_control(int first, int last, int control, int style)
{
    set_controls_on(first, last, 0, style);
    toggle_control(control, style);
}
