// MATCH: exact
// Oracle function at virtual address 0x00524fb0.

extern char text_colour;
extern int DAT_0071c460;
extern int DAT_0071c464;
int draw_text();
int clear_screen();
int save_screen();
int draw_editor_positions();

void draw_editor_labels()
{
    clear_screen(0xa);
    text_colour = 11;
    draw_text("L: Speed", 3, 0x14, 0);
    draw_text("R: Speed", 3, 0x2d, 0);
    draw_text(&DAT_0071c460, 3, 0x73, 0);
    draw_text(&DAT_0071c464, 3, 0x91, 0);
    save_screen();
    draw_editor_positions(0);
}
