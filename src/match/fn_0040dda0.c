// MATCH: exact
// Oracle function at virtual address 0x0040dda0.

extern int network_player;
extern int network_mode;
extern unsigned char session_type;
extern unsigned char DAT_006b4756;
extern int panel_control;
extern int draw_panel_control();
extern int close_panel();
extern int FUN_00472f60();
extern int FUN_00523390();
extern int FUN_005270a0();
extern int send_race_action();

void FUN_0040dda0(void)
{
    switch (panel_control) {
    case 0:
        if (network_mode != 0 && network_player == 0) {
            send_race_action(1, 0, 0x6c, DAT_006b4756, session_type);
        }
        close_panel(0);
        FUN_00523390();
        FUN_005270a0();
        return;
    default:
        if ((DAT_006b4756 >> panel_control - 1 & 1) != 0) {
            DAT_006b4756 = ((&DAT_006b4756)[0] + 0) & ~(1 << panel_control - 1);
        }
        else {
            DAT_006b4756 = (DAT_006b4756 + 0) | 1 << panel_control - 1;
        }
        FUN_00472f60(panel_control, 2);
        draw_panel_control(panel_control, 0);
        return;
    }
}
