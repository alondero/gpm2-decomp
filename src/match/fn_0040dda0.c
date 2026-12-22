// MATCH: exact
// Oracle function at virtual address 0x0040dda0.

extern int network_player;
extern int network_mode;
extern unsigned char session_type;
extern unsigned char DAT_006b4756;
extern int panel_control;
extern int FUN_00406830();
extern int FUN_00406e20();
extern int FUN_00472f60();
extern int FUN_00523390();
extern int FUN_005270a0();
extern int FUN_00532960();

void FUN_0040dda0(void)
{
    switch (panel_control) {
    case 0:
        if (network_mode != 0 && network_player == 0) {
            FUN_00532960(1, 0, 0x6c, DAT_006b4756, session_type);
        }
        FUN_00406e20(0);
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
        FUN_00406830(panel_control, 0);
        return;
    }
}
