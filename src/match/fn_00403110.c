// MATCH: exact
// Oracle function at virtual address 0x00403110.

extern int DAT_00695f20;
extern int DAT_00697450;
extern int common_button_pictures;
extern int DAT_006be740;
extern int DAT_006becd0;
extern int DAT_006cccd0;
extern int DAT_006db300;
extern int DAT_006dbc80;
extern int DAT_006dc280;
extern int DAT_006dc7f0;
extern int DAT_006dfb10;
extern int DAT_006e8bd0;
extern int DAT_006e9340;
extern int DAT_006f7360;
extern int DAT_006f7364;
extern int DAT_006f7368;
extern int DAT_006f736c;
extern int DAT_006f7390;
extern int DAT_006f7cf0;
int load_file();

void FUN_00403110()
{
    load_file("gpm.pal", &DAT_006e8bd0, 0x300);
    load_file("menubox.edy", &DAT_006dc7f0, 0xc00);
    load_file("panel.edy", &DAT_006dfb10, 0x5c00);
    load_file("panel8.edy", &DAT_006dc280, 0x480);
    load_file("panel16.edy", &DAT_006dbc80, 0x600);
    load_file("panel20.edy", &DAT_006db300, 0x960);
    load_file("thinfont.edy", DAT_006be740, 0x6780);
    load_file("mini_std.edy", &DAT_006f7390, 0x960);
    load_file("red_over.edy", &DAT_00695f20, 0x14a0);
    load_file("genlarge.edy", common_button_pictures, 0xce40);
    load_file("fontgsm.edy", &DAT_006e9340, 0xe000);
    load_file("hexhots.edy", &DAT_00697450, 0x5400);
    load_file("mc_mono.edy", DAT_006f7360, 0xf04c);
    load_file("mc_color.edy", DAT_006f7364, 0xf04c);
    load_file("mc_mono2.edy", DAT_006f7368, 0xf04c);
    load_file("mc_colo2.edy", DAT_006f736c, 0xf04c);
    load_file("fontglg.edy", &DAT_006becd0, 0xe000);
    load_file("font15.edy", &DAT_006cccd0, 0xe000);
    load_file("letter2.edy", &DAT_006f7cf0, 0xe000);
}
