// MATCH: exact
// Oracle function at virtual address 0x00524fb0.

extern char text_colour;
extern int DAT_0071c460;
extern int DAT_0071c464;
int draw_text();
int FUN_0040fba0();
int save_screen();
int FUN_005250f0();

void FUN_00524fb0()
{
    FUN_0040fba0(0xa);
    text_colour = 11;
    draw_text("L: Speed", 3, 0x14, 0);
    draw_text("R: Speed", 3, 0x2d, 0);
    draw_text(&DAT_0071c460, 3, 0x73, 0);
    draw_text(&DAT_0071c464, 3, 0x91, 0);
    save_screen();
    FUN_005250f0(0);
}
