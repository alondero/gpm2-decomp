// MATCH: exact
// Oracle function at virtual address 0x0043e430.

extern char points_for_place[];
extern char panel_text[];
extern int scratch_buffer;
extern int panel_control;
extern char DAT_007170d0[];
extern int draw_panel_control();
extern int close_panel();
extern int refresh_panel();
extern int show_customise_game_panel();
extern int FUN_0046f700();
extern int atoi();
extern int sprintf();

void winning_points_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_18 = 0x32;
    _f.local_10 = 0;
    _f.local_4 = scratch_buffer;
    switch (panel_control) {
    case -1:
        FUN_0046f700(2, 0x16);
        return;
    case 1:
        for (_f.local_14 = 0; _f.local_14 < 0x15; _f.local_14++) {
            *(short *)(points_for_place + _f.local_14 * 2) = *(int *)(_f.local_4);
            _f.local_4 += 4;
        }
    case 0:
        close_panel(4);
        show_customise_game_panel();
        return;
    default:
        _f.local_c = panel_control - 2;
        _f.local_8 = atoi((int)(panel_text + panel_control * 0x32));
        _f.local_8 = _f.local_8 < 0x55 ? _f.local_8 : 0x55;
        *(short *)(points_for_place + _f.local_c * 2) = _f.local_8;
        sprintf((int)(panel_text + panel_control * 0x32), (int)DAT_007170d0, *(short *)(points_for_place + _f.local_c * 2));
        draw_panel_control(panel_control, 0);
        refresh_panel();
        return;
    }
}
