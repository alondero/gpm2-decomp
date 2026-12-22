// MATCH: exact
// Oracle function at virtual address 0x00447210.

extern unsigned int _DAT_0069c850;
int draw_panel_title(int param_1);
int FUN_00447270(int param_1);
int FUN_00447300(int param_1, int param_2);

void draw_car_colours_panel(void)
{
    int local_8;

    local_8 = 0;
    _DAT_0069c850 = draw_panel_title(0);
    for (; local_8 < 0xd; local_8 = local_8 + 1) {
        FUN_00447300(local_8, 0);
    }
    FUN_00447270(0);
}
