// MATCH: exact
// Oracle function at virtual address 0x004d7390.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern char text_buffer;
extern short player_team;
extern char text_colour;
extern char title_buffer;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);
int FUN_004de500(int param_1, int param_2);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();
int strcpy();

void draw_mail_list_page(void)
{
    int iVar1;
    int local_134;
    int ii;
    int vv;
    int ff;
    int ss;
    int cc;
    int cccc;
    char local_130 [300];

    local_134 = 1;
    draw_page_background(0x1d);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x92c, &title_buffer, 0xff);
    iVar1 = (int)&title_buffer;
    LoadStringA(app_instance, 0x3b3a, &text_buffer, 0xff);
    ii = (int)&text_buffer;
    FUN_004e4810(ii, iVar1, 0x5f, 0x38);
    text_colour = 100;
    LoadStringA(app_instance, 0x92a, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    draw_text(ff, 0x5f, 0x4b, 0);
    text_colour = 0xb;
    for (; local_134 < 0xf; local_134 = local_134 + 1) {
        cccc = FUN_004de500((int)player_team, local_134);
        if (cccc == 0) {
            LoadStringA(app_instance, 0x9f6, &text_buffer, 0xff);
            vv = (int)&text_buffer;
            strcpy(local_130, vv);
        }
        else {
            LoadStringA(app_instance, 0x9f7, &text_buffer, 0xff);
            cc = (int)&text_buffer;
            sprintf(local_130, cc, cccc);
        }
        LoadStringA(app_instance, local_134 + 0x77, &text_buffer, 0xff);
        ss = (int)&text_buffer;
        draw_text(ss, 0x5f, local_134 * 0x10 + 0x50, 0);
        draw_text(local_130, 0x14a, local_134 * 0x10 + 0x50, 0);
    }
}
