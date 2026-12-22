// MATCH: exact
// Oracle function at virtual address 0x00464750.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern int page_choice_1;
extern int page_choice_3;
extern char team_names;
extern int DAT_006b7414;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern unsigned char *PTR_s_Electrical_System_0071d330;
int close_panel(unsigned char param_1);
int refresh_panel(void);
int FUN_0040d630(int param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00462e80(void);
int FUN_004641b0(int param_1, int param_2);
unsigned int FUN_00464a80(int param_1, int param_2, int param_3);
int FUN_00464bd0(int param_1, int param_2, int param_3, unsigned char param_4);
int book_payment(unsigned int param_1, int param_2, int param_3);
int FUN_00477e50(void);
unsigned char * newest_part(int param_1, int param_2);
int sprintf();

void FUN_00464750(void)
{
    struct {
        int tail;
        int head;
        char local_cc[200];
    } s;

    if (panel_control == 1) {
        close_panel(0);
        if (book_payment((int)player_team, 0x16, DAT_006b7414) != 3) {
            FUN_00464a80(page_choice_1, (int)player_team, page_choice_3);
            FUN_00464bd0(page_choice_1, (int)player_team, page_choice_3, 1);
            FUN_0040d630(1);
            LoadStringA(app_instance, 0x1f3c, &text_buffer, 0xff);
            s.head = (int)&text_buffer;
            sprintf(s.local_cc, s.head,
                &team_names + (unsigned int)teams[page_choice_1].name * 0x14,
                (&PTR_s_Electrical_System_0071d330)[page_choice_3],
                (&PTR_s_Electrical_System_0071d330)[page_choice_3]);
            LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
            s.tail = (int)&title_buffer;
            show_message(main_window, s.local_cc, s.tail, 0);
            if ((int)newest_part(page_choice_1, page_choice_3) >= (int)newest_part((int)player_team, page_choice_3)) {
                FUN_004641b0((int)player_team, page_choice_3);
            }
            FUN_00477e50();
        }
        else {
            refresh_panel();
        }
    }
    else if (panel_control == 0) {
        close_panel(4);
        FUN_00462e80();
    }
}
