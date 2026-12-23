// MATCH: exact
// Oracle function at virtual address 0x0043e430.

extern char points_for_place[];
extern char panel_text[];
extern int scratch_buffer;
extern int panel_control;
extern int draw_panel_control();
extern int close_panel();
extern int refresh_panel();
extern int show_customise_game_panel();
extern int next_panel_text_field();
extern int atoi();
extern int sprintf();

void winning_points_panel_action(void)
{
    int entered_2;
    int this_scratch_buffer;
    int k;
    int unread;
    int the_unread;
    int local_c;

    unread = 0x32;
    the_unread = 0;
    this_scratch_buffer = scratch_buffer;
    switch (panel_control) {
    case -1:
        next_panel_text_field(2, 0x16);
        return;
    case 1:
        for (k = 0; k < 0x15; k++) {
            *(short *)(points_for_place + k * 2) = *(int *)(this_scratch_buffer);
            this_scratch_buffer += 4;
        }
    case 0:
        close_panel(4);
        show_customise_game_panel();
        return;
    default:
        local_c = panel_control - 2;
        entered_2 = atoi((int)(panel_text + panel_control * 0x32));
        entered_2 = entered_2 < 0x55 ? entered_2 : 0x55;
        *(short *)(points_for_place + local_c * 2) = entered_2;
        sprintf((int)(panel_text + panel_control * 0x32), "%d", *(short *)(points_for_place + local_c * 2));
        draw_panel_control(panel_control, 0);
        refresh_panel();
        return;
    }
}
