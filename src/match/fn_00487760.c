// MATCH: exact
// Oracle function at virtual address 0x00487760.

extern unsigned int DAT_00638cf4;
extern unsigned short race_flags;
extern unsigned int page_draw;
extern unsigned int _DAT_0066d3b8;
int stop_page_timer(void);
int draw_race_page(void);
int draw_race_buttons(unsigned int param_1, int param_2);

void stop_race_clock(void)
{
    _DAT_0066d3b8 = 0;
    if (DAT_00638cf4 == 0) {
        if ((race_flags & 0x100) != 0) {
            DAT_00638cf4 = 1;
        }
        else {
            DAT_00638cf4 = 0;
        }
    }
    race_flags = race_flags & 0xfeff;
    stop_page_timer();
    if (page_draw == draw_race_page) {
        draw_race_buttons(0, 1);
    }
}
