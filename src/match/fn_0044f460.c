// MATCH: exact
// Oracle function at virtual address 0x0044f460.

void draw_control();

void FUN_0044f460(int control, int param_2)
{
    if (control != 0) {
        if (param_2 != 0) {
            draw_control(control, 0);
        } else {
            draw_control(control, 4);
        }
    }
}
