// MATCH: exact
// Oracle function at virtual address 0x0044fe90.

extern char DAT_00692fac[];
void draw_control();

void undim_control(int control, int redraw)
{
    *(int *)&DAT_00692fac[control * 64] &= -4;
    if (redraw != 0) {
        draw_control(control, 0);
    } else {
        draw_control(control, 4);
    }
}
