// MATCH: exact
// Oracle function at virtual address 0x0044fe90.

extern char DAT_00692fac[];
void draw_control();

void undim_control(int param_1, int param_2)
{
    *(int *)&DAT_00692fac[param_1 * 64] &= -4;
    if (param_2 != 0) {
        draw_control(param_1, 0);
    } else {
        draw_control(param_1, 4);
    }
}
