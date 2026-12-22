// MATCH: exact
// Oracle function at virtual address 0x00455820.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern short DAT_00645d02;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char param_1);
int FUN_0042cbf0();
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_page_busy(int a1);
int FUN_00450770(void);
int icon_bar_action(void);
int FUN_00453950();
int FUN_00453b20(void);
unsigned int FUN_00459df0(int param_1);
int FUN_0045a3c0(void);
int FUN_0045ebd0(void);
int FUN_0045f220(void);
int FUN_00462e60(char param_1);
int FUN_00464f30(int param_1);
int FUN_004655a0(int param_1, int param_2);
int FUN_00465780(int param_1);
int FUN_00467da0();
int FUN_0046d620(void);
int FUN_00477b50(void);
int FUN_00480000(int param_1);
int FUN_005135d0(int a1, int a2, int a3);

void FUN_00455820(void)
{
#pragma pack(push, 1)
    struct {
        char * s4;
        char * s3;
        int sel;
        char * s2;
        char * s1;
        unsigned char bvar;
        unsigned char _pad1[3];
        int valid;
        int result;
    } _f;
#pragma pack(pop)

    _f.bvar = 0;
    _f.result = 0;
    _f.valid = 1;
    switch(active_control) {
    case 0:
        if ((DAT_00645d02 != 5) && (DAT_00645d02 != 7)) {
            advance_game(0);
        }
        break;
    case 1:
        if (DAT_00645d02 == 6) {
            FUN_00462e60(2);
        }
        else {
            FUN_0045ebd0();
        }
        return;
    case 2:
        if (DAT_00645d02 == 6) {
            FUN_00462e60(1);
        }
        else {
            if (player_team == page_choice_1) {
                if (FUN_004655a0(page_choice_1, page_choice_2) != 0) {
                    FUN_0045f220();
                }
                else {
                }
            }
            else {
                LoadStringA(app_instance, 0x1a05, &title_buffer, 0xff);
                _f.s1 = &title_buffer;
                LoadStringA(app_instance, 0x1a04, &text_buffer, 0xff);
                _f.s2 = &text_buffer;
                show_message(main_window, _f.s2, _f.s1, 0);
            }
        }
        return;
    case 3:
        if (DAT_00645d02 == 0) {
            FUN_00453950();
        }
        else if (DAT_00645d02 == 5) {
            FUN_005135d0((int)player_team, page_choice_2, 0);
        }
        else if (DAT_00645d02 == 6) {
            FUN_00477b50();
        }
        else if (DAT_00645d02 == 7) {
            FUN_00467da0();
        }
        else {
            FUN_00480000((int)DAT_00645d02);
        }
        return;
    case 4:
        _f.result = FUN_00459df0(page_choice_2);
        break;
    default:
        _f.sel = ui_mode == 10 ? panel_controls[panel_control].value : page_controls[active_control].value;
        if (_f.sel >= 100) {
            FUN_0042cbf0();
            icon_bar_action();
            return;
        }
    }
    if ((_f.result == 0) && (player_team == page_choice_1)) {
        _f.valid = FUN_004655a0(page_choice_1, page_choice_2);
    }
    if (((((player_team == page_choice_1) || (active_control < 5)) || (active_control == 0x14)) ||
        (active_control == 0x15)) && (_f.valid != 0)) {
        switch(active_control) {
        case 0xe:
            FUN_00465780(3);
            break;
        case 0xf:
            FUN_00464f30(2);
            break;
        case 0x10:
            FUN_0046d620();
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 0xb:
        case 0xc:
        case 0xd:
            if (active_control == 0xd) {
                page_choice_3 = 10;
            }
            else {
                page_choice_3 = active_control - 5;
            }
            FUN_0045a3c0();
            break;
        }
    }
    else if (player_team != page_choice_1) {
        LoadStringA(app_instance, 0x1a07, &title_buffer, 0xff);
        _f.s3 = &title_buffer;
        LoadStringA(app_instance, 0x1a06, &text_buffer, 0xff);
        _f.s4 = &text_buffer;
        show_message(main_window, _f.s4, _f.s3, 0);
        active_control = 9999;
    }
    if (_f.valid == 0) {
        FUN_00450770();
    }
    if (_f.result == 1) {
        FUN_00453b20();
        show_page_busy(0);
    }
}
