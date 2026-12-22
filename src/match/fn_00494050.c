// MATCH: exact
// Oracle function at virtual address 0x00494050.

extern int DAT_00661140;
int draw_panel_text();
int load_backdrop();

void draw_qualifying_news_panel()
{
    load_backdrop("qualdlog.pcx", 0x34);
    draw_panel_text(&DAT_00661140, 0x14, 0x78, 0, 0xdc);
}
