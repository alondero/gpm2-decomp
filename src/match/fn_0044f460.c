// MATCH: exact
// Oracle function at virtual address 0x0044f460.

void draw_control();

void FUN_0044f460(int param_1, int param_2)
{
    if (param_1 != 0) {
        if (param_2 != 0) {
            draw_control(param_1, 0);
        } else {
            draw_control(param_1, 4);
        }
    }
}
