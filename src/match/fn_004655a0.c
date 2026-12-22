// MATCH: exact
// Oracle function at virtual address 0x004655a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "engine.h"
#include "chassis.h"
#include "team.h"

extern char text_buffer;
extern short player_team;
extern int main_window;
extern int app_instance;
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0046ec20(void);
int book_payment(unsigned int param_1, int param_2, int param_3);
unsigned char * money_text(unsigned int param_1);
int FUN_004cff40(int param_1, int param_2);
int FUN_004d0030(unsigned int param_1, int param_2);
int FUN_004d0200(int param_1, int param_2, unsigned short param_3);
int sprintf();

int FUN_004655a0(int param_1, int param_2)
{
    struct {
        char *title2;
        char *title1;
        unsigned int value;
        int result;
        char text[200];
    } s;

    s.value = FUN_004cff40(param_1, param_2);
    s.result = 0;
    if ((chassis[param_1][param_2].season_built == -1) ||
        (0xfe <= chassis[param_1][param_2].season_built)) {
        LoadStringA(app_instance, 0x242b, &text_buffer, 0xff);
        s.title1 = &text_buffer;
        sprintf(s.text, s.title1, money_text(s.value));
        LoadStringA(app_instance, 0x67, &text_buffer, 0xff);
        s.title2 = &text_buffer;
        if (show_message(main_window, s.text, s.title2, 4) == 6) {
            FUN_004d0200(param_1, param_2, teams[player_team].chassis_year - 0x7cc);
            book_payment((int)player_team, 0xf, FUN_004d0030(param_1, 1));
            book_payment((int)player_team, 0x10,
                engines[(unsigned int)teams[player_team].engine].price);
            FUN_0046ec20();
            s.result = 1;
        }
    }
    else {
        s.result = 1;
    }
    return s.result;
}
