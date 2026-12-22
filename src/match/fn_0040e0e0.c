// MATCH: exact
// Oracle function at virtual address 0x0040e0e0.

extern unsigned short game_options;
extern unsigned int panel_control;
int draw_panel_control(int param_1, unsigned char param_2);
int close_panel(unsigned char param_1);
int FUN_00472f60(int param_1, int param_2);
int FUN_00523390(void);
int FUN_005270a0(void);

void FUN_0040e0e0(void)
{
    switch (panel_control) {
    case 0:
        close_panel(0);
        FUN_00523390();
        FUN_005270a0();
        break;
    default:
        FUN_00472f60(panel_control, 2);
        draw_panel_control(panel_control, 0);
        if (((int)(unsigned int)game_options >> (panel_control + 3) & 1) != 0) {
            game_options = ~(1 << (panel_control + 3)) & game_options;
        }
        else {
            game_options = (1 << (panel_control + 3)) | game_options;
        }
        break;
    }
}
