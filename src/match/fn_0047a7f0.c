// MATCH: exact
// Oracle function at virtual address 0x0047a7f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char mail_count;
extern short page_context;
extern unsigned char DAT_0067dc07;
extern unsigned int DAT_0067dc08;
extern unsigned char DAT_00680394;
extern unsigned char DAT_00680395;
extern int page_choice_3;
extern char DAT_0069edf2;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern int active_control;
int advance_game(char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0047b0f0(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int show_new_mail_page(void);
unsigned int send_mail(int param_1, unsigned int param_2, unsigned short param_3);
int show_mail_from(int param_1, unsigned int param_2);

void sponsor_deal_page_action(void)
{
    int iVar1;
    int ff;
    int uVar1;

    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        LoadStringA(app_instance, 0x69, &title_buffer, 0xff);
        iVar1 = (int)&title_buffer;
        LoadStringA(app_instance, 0x241a, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        if (show_message(main_window, ff, iVar1, 4) == 6) {
            uVar1 = *(short *)(&mail_count + player_team * 2);
            *(short *)(&mail_count + player_team * 2) = (short)page_choice_3;
            FUN_0047b0f0(DAT_0067dc07, (int)player_team, DAT_00680395, DAT_0067dc08, DAT_00680394);
            *(unsigned short *)(&mail_count + player_team * 2) = uVar1;
            ((char (*)[0xe78])&DAT_0069edf2)[player_team][DAT_00680395] = 1;
            if (page_context == 10) {
                show_new_mail_page();
            }
            else {
                show_mail_from((int)player_team, page_choice_3);
            }
        }
        break;
    case 2:
        uVar1 = *(short *)(&mail_count + player_team * 2);
        *(short *)(&mail_count + player_team * 2) = (short)page_choice_3;
        send_mail((int)player_team, 0, 4, 1, 0, 0xffffffff);
        *(unsigned short *)(&mail_count + player_team * 2) = uVar1;
        if (page_context == 10) {
            show_new_mail_page();
        }
        else {
            show_mail_from((int)player_team, page_choice_3);
        }
        break;
    }
}
