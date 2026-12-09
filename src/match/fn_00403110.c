// MATCH: exact
// Oracle function at virtual address 0x00403110. Written by tools/match_auto.py.

extern int DAT_00695f20;
extern int DAT_00697450;
extern int DAT_006be738;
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
int FUN_00403340();

void FUN_00403110()
{
    FUN_00403340("gpm.pal", &DAT_006e8bd0, 0x300);
    FUN_00403340("menubox.edy", &DAT_006dc7f0, 0xc00);
    FUN_00403340("panel.edy", &DAT_006dfb10, 0x5c00);
    FUN_00403340("panel8.edy", &DAT_006dc280, 0x480);
    FUN_00403340("panel16.edy", &DAT_006dbc80, 0x600);
    FUN_00403340("panel20.edy", &DAT_006db300, 0x960);
    FUN_00403340("thinfont.edy", DAT_006be740, 0x6780);
    FUN_00403340("mini_std.edy", &DAT_006f7390, 0x960);
    FUN_00403340("red_over.edy", &DAT_00695f20, 0x14a0);
    FUN_00403340("genlarge.edy", DAT_006be738, 0xce40);
    FUN_00403340("fontgsm.edy", &DAT_006e9340, 0xe000);
    FUN_00403340("hexhots.edy", &DAT_00697450, 0x5400);
    FUN_00403340("mc_mono.edy", DAT_006f7360, 0xf04c);
    FUN_00403340("mc_color.edy", DAT_006f7364, 0xf04c);
    FUN_00403340("mc_mono2.edy", DAT_006f7368, 0xf04c);
    FUN_00403340("mc_colo2.edy", DAT_006f736c, 0xf04c);
    FUN_00403340("fontglg.edy", &DAT_006becd0, 0xe000);
    FUN_00403340("font15.edy", &DAT_006cccd0, 0xe000);
    FUN_00403340("letter2.edy", &DAT_006f7cf0, 0xe000);
}
