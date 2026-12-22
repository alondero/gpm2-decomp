// MATCH: exact
// Oracle function at virtual address 0x00477ce0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern int page_choice_1;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_00715080;
extern unsigned char team_bar_shown;
extern char s_td_rad_pcx_00717e70[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int load_backdrop(char *param_1, unsigned int param_2);
int save_screen(void);
int sprintf();

void draw_research_menu_page(void)
{
    int iVar1;
    int iVar2;

    char local_68 [100];

    load_backdrop(s_td_rad_pcx_00717e70, 0x14);
    save_screen();
    DAT_00715080 = 0xff;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b38, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_text(iVar1, 0x1e, 0x23, 4);
    LoadStringA(app_instance, 0x1edc, &text_buffer, 0xff);
    iVar2 = (int)&text_buffer;
    sprintf(local_68, iVar2,
        &team_names + (unsigned int)teams[page_choice_1].name * 0x14);
    draw_text(local_68, 0x1e, 0x118, 0);
    (*(unsigned char *)((char *)&team_bar_shown + 0)) = 0;
}
