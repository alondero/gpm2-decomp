// MATCH: exact
// Oracle function at virtual address 0x00524e90.

extern int page_flags;
extern char ui_mode;
extern int panel_flags;
extern int active_control;
void mark_editor_point();
void refresh_editor_positions();

void track_edit_page_action()
{
    int pp;

    if (active_control == 1) {
        if (ui_mode == 0xa) {
            pp = panel_flags & 1;
        } else {
            pp = page_flags & 1;
        }
        if (pp != 0) {
            mark_editor_point(0);
            refresh_editor_positions(1);
        }
    }
}
