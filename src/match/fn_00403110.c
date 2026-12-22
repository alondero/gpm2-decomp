// MATCH: exact
// Oracle function at virtual address 0x00403110.

extern int DAT_00695f20;
extern int DAT_00697450;
extern int common_button_pictures;
extern int thin_font;
extern int big_font;
extern int font_15;
extern int DAT_006db300;
extern int DAT_006dbc80;
extern int DAT_006dc280;
extern int DAT_006dc7f0;
extern int panel_pictures;
extern int game_colours;
extern int regular_font;
extern int DAT_006f7360;
extern int DAT_006f7364;
extern int DAT_006f7368;
extern int DAT_006f736c;
extern int small_pictures;
extern int letter_font_2;
int load_file();

void load_common_pictures()
{
    load_file("gpm.pal", &game_colours, 0x300);
    load_file("menubox.edy", &DAT_006dc7f0, 0xc00);
    load_file("panel.edy", &panel_pictures, 0x5c00);
    load_file("panel8.edy", &DAT_006dc280, 0x480);
    load_file("panel16.edy", &DAT_006dbc80, 0x600);
    load_file("panel20.edy", &DAT_006db300, 0x960);
    load_file("thinfont.edy", thin_font, 0x6780);
    load_file("mini_std.edy", &small_pictures, 0x960);
    load_file("red_over.edy", &DAT_00695f20, 0x14a0);
    load_file("genlarge.edy", common_button_pictures, 0xce40);
    load_file("fontgsm.edy", &regular_font, 0xe000);
    load_file("hexhots.edy", &DAT_00697450, 0x5400);
    load_file("mc_mono.edy", DAT_006f7360, 0xf04c);
    load_file("mc_color.edy", DAT_006f7364, 0xf04c);
    load_file("mc_mono2.edy", DAT_006f7368, 0xf04c);
    load_file("mc_colo2.edy", DAT_006f736c, 0xf04c);
    load_file("fontglg.edy", &big_font, 0xe000);
    load_file("font15.edy", &font_15, 0xe000);
    load_file("letter2.edy", &letter_font_2, 0xe000);
}
