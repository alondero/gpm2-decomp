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
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int sign_sponsor(int sponsor, int team, int slot, int amount, unsigned int races);
int show_new_mail_page(void);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
int show_mail_from(int team, unsigned int param_2);

void sponsor_deal_page_action(void)
{
    int title_8;
    int text_4;
    int uVar1;

    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        LoadStringA(app_instance, 0x69, &title_buffer, 0xff);
        title_8 = (int)&title_buffer;
        LoadStringA(app_instance, 0x241a, &text_buffer, 0xff);
        text_4 = (int)&text_buffer;
        if (show_message(main_window, text_4, title_8, 4) == 6) {
            uVar1 = *(short *)(&mail_count + player_team * 2);
            *(short *)(&mail_count + player_team * 2) = (short)page_choice_3;
            sign_sponsor(DAT_0067dc07, (int)player_team, DAT_00680395, DAT_0067dc08, DAT_00680394);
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
