// MATCH: exact
// Oracle function at virtual address 0x0040dd00.

extern unsigned char DAT_006b9560;
extern unsigned int panel_y;
extern unsigned int panel_x;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0040dd00(unsigned int param_1, int param_2, int param_3)
{
    FUN_00427b70(panel_x + 0xb4, param_2 * 0x30 + 0x1e + panel_y, 0x28, 0x24, 0xe);
    draw_picture(param_1, panel_x + 0xb4, param_2 * 0x30 + 0x1e + panel_y, 0x28, 0x24,
        &DAT_006b9560);
    if (param_3 != 0) {
        show_area(panel_x + 0xb4, param_2 * 0x30 + 0x1e + panel_y, 0x28, 0x24);
    }
}
