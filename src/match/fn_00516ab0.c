// MATCH: exact
// Oracle function at virtual address 0x00516ab0.

extern int panel_control;
extern int DAT_0054e138;
extern int page_choice_3;
extern unsigned char *DAT_00638ba8;
void close_panel();
void draw_tyre_sets();

void pit_job_menu_panel_action(void)
{
    int mode;

    mode = panel_control;
    goto condition;
body:
    DAT_00638ba8[DAT_0054e138 * 3 + page_choice_3 * 0x606 + 0x519] = 100;
    DAT_00638ba8[DAT_0054e138 * 3 + page_choice_3 * 0x606 + 0x518] = 0;
    DAT_00638ba8[DAT_0054e138 * 3 + page_choice_3 * 0x606 + 0x517] = panel_control + 6;
    DAT_00638ba8[page_choice_3 * 0x606 + 0x511] = DAT_0054e138;
tail:
    do {
        close_panel(0);
        if (panel_control != 0) {
            draw_tyre_sets(1);
        }
        goto end;
    dead_end_jump: goto end;
    condition: ;
    } while (mode == 0);
    goto body;
end:
    ;
}
