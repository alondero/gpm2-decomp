// MATCH: exact
// Oracle function at virtual address 0x00409dc0.

#include "team.h"

extern int network_mode;
extern char DAT_00697439;
extern short race_index;
extern int DAT_006b9554;
extern char text_buffer[];
extern char DAT_006dc700;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern unsigned char DAT_0071505c;
extern char DAT_00715074;
extern unsigned char team_bar_shown;
extern int DAT_00715400;
extern int DAT_00715408;
extern short current_year;
extern int FUN_00409c50();
extern int FUN_00409cf0(char);
extern int FUN_0040a750();
extern int FUN_0040a770();
extern int FUN_0040a840();
extern int FUN_0040ac00();
extern int FUN_0040adf0();
extern int FUN_0040ae50();
extern int show_race_news_options_panel();
extern int show_sound_options_panel();
extern int show_toolbar_options_page();
extern int show_credits_panel();
extern int FUN_004114f0();
extern int FUN_00411600();
extern int FUN_00411700();
extern int FUN_00411a40();
extern int save_screen();
extern int show_customise_game_panel();
extern int show_main_picture_page();
extern int refresh_area();
extern int show_message();
extern int FUN_004ab610();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void advance_game(char key)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int text_2;
        int title_2;
        int text_3;
        int title_3;
        char local_c;
        char pad_1[3];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0x270f;
    _f.local_8 = 0;
    _f.local_c = 0;
    if (team_bar_shown == 0) {
    }
    else {
        if (key == 0 && FUN_00409c50() != 0) {
            _f.local_8 = 1;
        }
        switch (key) {
        case 0x25:
            if (DAT_00715074 == 2) {
                _f.local_c = 1;
                _f.local_8 = 1;
            }
            else {
                if (DAT_00715074 == 3) {
                    _f.local_c = 2;
                    _f.local_8 = 1;
                }
                else {
                    return;
                }
            }
            break;
        case 0x27:
            if (DAT_00715074 == 1) {
                _f.local_c = 2;
                _f.local_8 = 1;
            }
            else {
                if (DAT_00715074 == 2) {
                    _f.local_c = 3;
                    _f.local_8 = 1;
                }
                else {
                    return;
                }
            }
            break;
        case 0x26:
            if (DAT_00715408 > 0) {
                DAT_00715408--;
                FUN_0040ae50(DAT_00715408);
            }
            return;
        case 0x28:
            if (DAT_00715408 == 0x270f) {
                DAT_00715408 = 0;
                FUN_0040ae50(DAT_00715408);
            }
            else {
                if ((DAT_00715408 + 0) < DAT_006b9554) {
                    DAT_00715408++;
                    FUN_0040ae50(DAT_00715408);
                }
            }
            return;
        case 0xd:
            if (DAT_00715408 == 0x270f) {
                return;
            }
            key = DAT_00715408 + 1;
            break;
        }
        if (_f.local_8 == 1) {
            FUN_0040adf0();
            refresh_area(0, 0x14, 0x280, 0x10e);
            FUN_00409cf0(_f.local_c);
            DAT_00715400 = 0;
        }
        else {
            if (key == 0x20) {
                FUN_0040a840();
            }
            switch (DAT_00715074) {
            case 1:
                if (key == 0) {
                    DAT_00715408 = FUN_0040ac00();
                }
                else {
                    _f.local_4 = 0x270f;
                    switch (key) {
                    case 1:
                    case 0x4f:
                    case 0x6f:
                        _f.local_4 = 0;
                        break;
                    case 2:
                    case 0x53:
                    case 0x73:
                        _f.local_4 = 1;
                        break;
                    case 3:
                    case 0x41:
                    case 0x61:
                        _f.local_4 = 2;
                        break;
                    case 4:
                    case 0x52:
                    case 0x72:
                        _f.local_4 = 3;
                        break;
                    case 5:
                    case 0x58:
                    case 0x78:
                        _f.local_4 = 4;
                        break;
                    }
                }
                switch (_f.local_4) {
                case 0:
                    FUN_0040a840();
                    DAT_006dc700 = 0;
                    FUN_004114f0(0);
                    DAT_006dc700 = 1;
                    break;
                case 1:
                    FUN_0040a840();
                    FUN_00411600(4);
                    DAT_006dc700 = 1;
                    break;
                case 2:
                    FUN_0040a840();
                    DAT_006dc700 = 0;
                    FUN_00411600(1);
                    DAT_006dc700 = 1;
                    break;
                case 3:
                    FUN_0040a840();
                    FUN_00411700();
                    break;
                case 4:
                    FUN_0040a840();
                    DAT_006dc700 = 0;
                    FUN_00411a40();
                    break;
                default:
                    break;
                }
                break;
            case 2:
                if (key == 0) {
                    DAT_00715408 = FUN_0040ac00();
                }
                else {
                    _f.local_4 = 0x270f;
                    switch (key) {
                    case 1:
                    case 0x53:
                    case 0x73:
                        _f.local_4 = 0;
                        break;
                    case 2:
                    case 0x43:
                    case 0x63:
                        _f.local_4 = 1;
                        break;
                    case 3:
                    case 0x48:
                    case 0x68:
                        _f.local_4 = 2;
                        break;
                    case 4:
                    case 0x4d:
                    case 0x6d:
                        _f.local_4 = 3;
                        break;
                    case 5:
                    case 0x4e:
                    case 0x6e:
                        _f.local_4 = 4;
                        break;
                    }
                }
                switch (_f.local_4) {
                case 0:
                    FUN_0040a840();
                    show_sound_options_panel(0);
                    break;
                case 1:
                    FUN_0040a840();
                    if (network_mode != 0) {
                        LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                        _f.title_3 = (int)title_buffer;
                        LoadStringA(app_instance, 0x3aa5, (int)text_buffer, 0xff);
                        _f.text_3 = (int)text_buffer;
                        show_message(main_window, _f.text_3, _f.title_3, 0);
                    }
                    else {
                        if (teams[0].scenario != 0 || FUN_004ab610() != 1) {
                            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                            _f.title_2 = (int)title_buffer;
                            LoadStringA(app_instance, 0x2433, (int)text_buffer, 0xff);
                            _f.text_2 = (int)text_buffer;
                            show_message(main_window, _f.text_2, _f.title_2, 0);
                        }
                        else {
                            if (DAT_0071505c != 0 || (race_index == 0 && current_year == 0x7cc)) {
                                save_screen();
                                DAT_00697439 = 0;
                                show_customise_game_panel();
                            }
                            else {
                                LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                                _f.title = (int)title_buffer;
                                LoadStringA(app_instance, 0x23a2, (int)text_buffer, 0xff);
                                _f.text = (int)text_buffer;
                                show_message(main_window, _f.text, _f.title, 0);
                            }
                        }
                    }
                    break;
                case 2:
                    FUN_0040a840();
                    show_toolbar_options_page();
                    break;
                case 3:
                    FUN_0040a840();
                    show_main_picture_page();
                    break;
                case 4:
                    FUN_0040a840();
                    show_race_news_options_panel();
                    break;
                default:
                    break;
                }
                break;
            case 3:
                if (key == 0) {
                    DAT_00715408 = FUN_0040ac00();
                }
                else {
                    _f.local_4 = 0x270f;
                    switch (key) {
                    case 1:
                    case 0x48:
                    case 0x68:
                        _f.local_4 = 0;
                        break;
                    case 2:
                    case 0x43:
                    case 0x63:
                        _f.local_4 = 1;
                        break;
                    case 3:
                    case 0x41:
                    case 0x61:
                        _f.local_4 = 2;
                        break;
                    }
                }
                switch (_f.local_4) {
                case 0:
                    FUN_0040a840();
                    FUN_0040a750();
                    break;
                case 2:
                    FUN_0040a840();
                    FUN_0040a770();
                    break;
                case 1:
                    FUN_0040a840();
                    show_credits_panel();
                    break;
                default:
                    break;
                }
                break;
            default:
                FUN_0040a840();
            }
            if (DAT_00715408 == 0x270f && _f.local_4 == 0x270f) {
                FUN_0040a840();
            }
        }
    }
}
