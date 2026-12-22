// MATCH: exact
// Oracle function at virtual address 0x0042a450.

extern int panel_x;
extern int panel_width;
extern int panel_control_count;
int FUN_0042a4c0(int param_1, int param_2);
int FUN_0042a680(int param_1);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);

void FUN_0042a450(void)
{
    int local_8;

    FUN_0044af20(panel_x + 0x14, 0x41, panel_width - 0x28, 0xee, 1);
    for (local_8 = 2; local_8 < panel_control_count; local_8 = local_8 + 1) {
        FUN_0042a4c0(local_8, 0);
    }
    FUN_0042a680(0);
}
