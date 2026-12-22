// MATCH: exact
// Oracle function at virtual address 0x0047cad0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char races_in_season;
extern short race_index;
extern char DAT_0069ee10;
extern char DAT_0069ee24;
extern char DAT_0069ee74;
extern char DAT_0069ee88;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00718698;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_0047cad0(int param_1)
{
    struct {
        int tt;
        int ww;
        int gg;
        int jj;
        unsigned int mm;
        int pp;
    } s;

    s.pp = 0;
    for (s.gg = 0; s.gg < 0x14; s.gg = s.gg + 1) {
        if ((unsigned char)(&DAT_0069ee10)[player_team * 0xe78 + s.gg] < 0x1a) {
            s.mm = (unsigned int)races_in_season - (int)race_index;
            if ((int)(unsigned int)(unsigned char)(&DAT_0069ee74)[player_team * 0xe78 + s.gg] > (int)s.mm) {
            }
            else {
                s.mm = (unsigned int)(unsigned char)(&DAT_0069ee74)[player_team * 0xe78 + s.gg];
            }
            s.pp = ((unsigned int *)(&DAT_0069ee24 + player_team * 0xe78))[s.gg] /
                (unsigned int)(unsigned char)(&DAT_0069ee88)[player_team * 0xe78 + s.gg] * s.mm + s.pp;
        }
    }
    if (param_1 != 0) {
        restore_area(0x14, 0x19a, 0x15e, 0x20);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x18cf, &text_buffer, 0xff);
    s.ww = (int)&text_buffer;
    s.jj = draw_text(s.ww, 0x14, 0x19a, 0);
    text_colour = 0xb;
    s.jj = FUN_004a61e0(&DAT_00718698, s.pp, s.jj + 4, 0x19a, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x18d0, &text_buffer, 0xff);
    s.tt = (int)&text_buffer;
    draw_text(s.tt, 0x14, 0x1aa, 0);
    if (param_1 != 0) {
        show_area(0x14, 0x19a, 0x15e, 0x20);
    }
}
