// MATCH: exact
// Oracle function at virtual address 0x004f4190.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define atol atol_hidden
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef atoi
#undef atol
#undef sprintf
#undef strcat
#undef strchr
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char DAT_006dfa30;
extern unsigned char text_buffer;
extern short player_team;
extern char panel_text;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern char DAT_0071b310;
int close_panel(int flags);
unsigned int change_cash(int team, int amount);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
char *money_text(int amount);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
unsigned int FUN_004f1dc0(unsigned int price, int param_2, unsigned int step);
unsigned int FUN_004f2d30(unsigned int param_1, int param_2);
unsigned int FUN_004f2d90(unsigned int team, unsigned int param_2, int param_3);
int FUN_00504890(int team, int param_2, int param_3, int param_4);
int atoi();
int atol();
int sprintf();
int strcat();
int strchr();

void FUN_004f4600(void)
{
#pragma pack(push, 1)
    struct {
        int ccccc;
        int cccc;
        int title;
        int format;
        int format_2;
        unsigned int amount;
        int entered;
        char text [300];
        int amount_2;
        unsigned int price;
    } _f;
#pragma pack(pop)

    _f.amount_2 = 0;
    _f.entered = atoi(&panel_text + 0xc8);
    if (FUN_004f2d90((int)player_team, page_choice_2, _f.entered) != 0) {
        if (teams[page_choice_1].security_adviser != 5) {
            _f.amount_2 = (unsigned int)teams[player_team].security_races_left *
                teams[player_team].security_cost;
        }
        _f.price = FUN_004f2d30(page_choice_2, _f.entered);
        _f.amount = atol(&panel_text + 0xfa);
        LoadStringA(app_instance, 0x270d, &text_buffer, 0xff);
        _f.format_2 = (int)&text_buffer;
        sprintf(_f.text, _f.format_2, _f.entered, money_text(_f.amount));
        if (((teams[player_team].security_adviser != 5) && (_f.amount_2 != 0)) &&
            (0 < teams[player_team].security_races_left)) {
            strcat(_f.text, &DAT_0071b310);
            LoadStringA(app_instance, 0x2711, &text_buffer, 0xff);
            _f.format = (int)&text_buffer;
            sprintf((char *)strchr(_f.text, 0), _f.format, money_text(_f.amount_2),
                (int)(&DAT_006dfa30 +
                (unsigned int)teams[page_choice_1].security_adviser * 0x24));
        }
        _f.price = FUN_004f1dc0(_f.price, (int)teams[player_team].security_haggle, 100);
        if (0 + _f.amount >= _f.price) {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            _f.title = (int)&title_buffer;
            if (show_message(main_window, _f.text, _f.title, 1) == 1) {
                if (_f.amount_2 != 0) {
                    change_cash((int)player_team, -_f.amount_2);
                }
                teams[player_team].security_races = (char)_f.entered;
                teams[player_team].security_races_left = teams[player_team].security_races;
                teams[player_team].security_adviser = (char)page_choice_2;
                teams[player_team].security_cost = _f.amount;
                send_mail((int)player_team, 0, 8, 2, page_choice_2, 0xffffffff);
                FUN_00504890((int)player_team, 4, page_choice_2, _f.entered);
                close_panel(0);
                show_page(0);
            }
        }
        else {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            _f.cccc = (int)&title_buffer;
            LoadStringA(app_instance, 0x3aa8, &text_buffer, 0xff);
            _f.ccccc = (int)&text_buffer;
            show_message(main_window, _f.ccccc, _f.cccc, 0);
        }
    }
}
