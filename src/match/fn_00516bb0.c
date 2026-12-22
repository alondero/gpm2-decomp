// MATCH: exact
// Oracle function at virtual address 0x00516bb0.

extern int pit_stop_choice;
extern unsigned char *DAT_00638ba8;
extern int page_choice_3;
void draw_driver_comments();
void draw_tyre_sets();
void reset_tyre_pressure();

void pit_tyres_chosen(char command)
{
    if (command != -1) {
        DAT_00638ba8[pit_stop_choice * 3 + page_choice_3 * 0x606 + 0x519] = 0x64;
        DAT_00638ba8[pit_stop_choice * 3 + page_choice_3 * 0x606 + 0x518] = 0;
        DAT_00638ba8[pit_stop_choice * 3 + page_choice_3 * 0x606 + 0x517] = command + 7;
        DAT_00638ba8[page_choice_3 * 0x606 + 0x511] = *(unsigned char *)&pit_stop_choice;
        reset_tyre_pressure(page_choice_3);
    }
    draw_tyre_sets(1);
    draw_driver_comments(1);
}
