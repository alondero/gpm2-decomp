// MATCH: exact
// Oracle function at virtual address 0x005250f0.

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern char DAT_00638d00;
extern short DAT_006811a0;
extern short DAT_006811a6;
extern char DAT_006811a8;
extern char DAT_006811ac;
extern char DAT_006f7390;
extern char s_L_pos____d_0071c470[];
extern char s_R_pos____d_0071c47c[];
extern char s_Total____d_0071c488[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void FUN_005250f0(int redraw)
{
    char text [32];

    if (redraw != 0) {
        restore_area(0x14, 0x73, 0x6e, 0x46);
    }
    draw_picture((int)(short)(&DAT_006811a6)[DAT_0054dfac * 7], 0x14, 0x73, 8, 8, &DAT_00638d00);
    draw_picture((int)(short)(&DAT_006811a6)[DAT_0054dfc8 * 7], 0x14, 0x91, 8, 8, &DAT_00638d00);
    draw_picture((int)(short)(&DAT_006811a6)[DAT_0054dfac * 7], 0x28, 0x73, 8, 8, &DAT_00638d00);
    draw_picture((int)(short)(&DAT_006811a6)[DAT_0054dfc8 * 7], 0x28, 0x91, 8, 8, &DAT_00638d00);
    draw_number((int)*(short *)(&DAT_006811a8 + DAT_0054dfac * 0xe), 0x3c, 0x73, 0);
    draw_number((int)*(short *)(&DAT_006811a8 + DAT_0054dfc8 * 0xe), 0x3c, 0x91, 0);
    draw_picture(*(short *)(&DAT_006811ac + DAT_0054dfac * 0xe) != 0, 100, 0x73, 0x14, 0x14, &DAT_006f7390)
        ;
    draw_picture(*(short *)(&DAT_006811ac + DAT_0054dfc8 * 0xe) != 0, 100, 0x91, 0x14, 0x14, &DAT_006f7390)
        ;
    sprintf(text, s_L_pos____d_0071c470, DAT_0054dfac);
    draw_text(text, 0x14, 0xa7, 0);
    sprintf(text, s_R_pos____d_0071c47c, DAT_0054dfc8);
    draw_text(text, 0x78, 0xa7, 0);
    sprintf(text, s_Total____d_0071c488, (int)DAT_006811a0);
    draw_text(text, 0xdc, 0xa7, 0);
    if (redraw != 0) {
        show_area(0x14, 0x73, 200, 100);
    }
}
