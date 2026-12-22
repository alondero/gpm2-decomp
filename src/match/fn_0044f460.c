// MATCH: exact
// Oracle function at virtual address 0x0044f460.

void draw_control();

void show_control_pressed(int control, int pressed)
{
    if (control != 0) {
        if (pressed != 0) {
            draw_control(control, 0);
        } else {
            draw_control(control, 4);
        }
    }
}
