// MATCH: exact
// Oracle function at virtual address 0x00422a10.

#include "window.h"
#include "staff.h"

extern short page_context;
extern char page_text[];
extern int page_choice_1;
extern int DAT_006b7420;
extern int DAT_006b7578;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern char DAT_00715ebc[];
extern char DAT_00715ec0[];
extern char DAT_00715ec4[];
extern char DAT_00715ec8[];
extern char DAT_00715ecc[];
extern char DAT_00715ed0[];
extern char DAT_00715ed4[];
extern char DAT_00715ed8[];
extern int active_control;
extern int advance_game();
extern int show_staff_page();
extern int FUN_00423180();
extern int FUN_00424d80();
extern int show_illegal_car_letter_page();
extern int FUN_004281c0();
extern int show_message();
extern int draw_control();
extern int next_page_text_field();
extern int show_vacancy_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atol();
extern int sprintf();
extern int strcpy();

void staff_offer_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int text_2;
        int title_2;
        int text_3;
        int title_3;
        int letter_number;
    } _f;
#pragma pack(pop)

    switch (active_control) {
    case -1:
        if (staff_kind == 7) {
            next_page_text_field(2, 4);
        }
        else {
            next_page_text_field(2, 5);
        }
        return;
    case 0:
        if (page_context == 0xa) {
        }
        else {
            advance_game(0);
        }
        return;
    case 1:
        if (page_context == 0xa) {
            show_vacancy_panel();
        }
        else {
            show_staff_page();
        }
        return;
    case 2:
        _f.letter_number = 0;
        switch (staff_kind) {
        case 4:
            if (((&designers[page_choice_1].assistant_salary[4])[0] + 0) > atol((int)(page_text + 0x64))) {
                _f.letter_number = 1;
            }
            break;
        case 5:
            if (((&engineers[page_choice_1].assistant_salary[4])[0] + 0) > atol((int)(page_text + 0x64))) {
                _f.letter_number = 1;
            }
            break;
        case 6:
            if ((mechanics[page_choice_1].assistant_salary[4] + 0) > atol((int)(page_text + 0x64))) {
                _f.letter_number = 1;
            }
            break;
        case 7:
            if (((&commercial_managers[page_choice_1].assistant_salary[4])[0] + 0) > atol((int)(page_text + 0x64))) {
                _f.letter_number = 1;
            }
            break;
        }
        if (_f.letter_number != 0) {
            switch (staff_kind) {
            case 4:
                sprintf((int)(page_text + 0x64), (int)DAT_00715ebc, designers[page_choice_1].assistant_salary[4]);
                break;
            case 5:
                sprintf((int)(page_text + 0x64), (int)DAT_00715ec0, engineers[page_choice_1].assistant_salary[4]);
                break;
            case 6:
                sprintf((int)(page_text + 0x64), (int)DAT_00715ec4, mechanics[page_choice_1].assistant_salary[4]);
                break;
            case 7:
                sprintf((int)(page_text + 0x64), (int)DAT_00715ec8, commercial_managers[page_choice_1].assistant_salary[4]);
                break;
            }
            strcpy((int)(windows[0].text[2]), (int)(page_text + 0x64));
            draw_control(2, 0);
            if (staff_kind == 7) {
                LoadStringA(app_instance, 0x12c, (int)title_buffer, 0xff);
                _f.title_3 = (int)title_buffer;
                LoadStringA(app_instance, 0x1fee, (int)text_buffer, 0xff);
                _f.text_3 = (int)text_buffer;
                show_message(main_window, _f.text_3, _f.title_3, 0);
            }
            else {
                LoadStringA(app_instance, 0x12c, (int)title_buffer, 0xff);
                _f.title_2 = (int)title_buffer;
                LoadStringA(app_instance, 0x1fed, (int)text_buffer, 0xff);
                _f.text_2 = (int)text_buffer;
                show_message(main_window, _f.text_2, _f.title_2, 0);
            }
        }
        return;
    case 3:
        if (atol((int)(page_text + 0x96)) <= 0) {
            switch (staff_kind) {
            case 4:
                sprintf((int)(page_text + 0x96), (int)DAT_00715ecc, designers[page_choice_1].contract_length);
                break;
            case 5:
                sprintf((int)(page_text + 0x96), (int)DAT_00715ed0, engineers[page_choice_1].contract_length);
                break;
            case 6:
                sprintf((int)(page_text + 0x96), (int)DAT_00715ed4, mechanics[page_choice_1].contract_length);
                break;
            case 7:
                sprintf((int)(page_text + 0x96), (int)DAT_00715ed8, commercial_managers[page_choice_1].contract_length);
                break;
            }
            draw_control(3, 0);
            strcpy((int)(windows[0].text[3]), (int)(page_text + 0x96));
            LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
            _f.title = (int)title_buffer;
            LoadStringA(app_instance, 0x1ff3, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            show_message(main_window, _f.text, _f.title, 0);
        }
        return;
    case 6:
        _f.letter_number = FUN_00423180(player_team, staff_kind, page_choice_1, atol((int)(page_text + 0x64)), atol((int)(page_text + 0x96)), atol((int)(page_text + 0xc8)), atol((int)(page_text + 0xfa)));
        if (_f.letter_number != 0) {
            FUN_00424d80(_f.letter_number, atol((int)(page_text + 0x64)), atol((int)(page_text + 0x96)), atol((int)(page_text + 0xc8)), atol((int)(page_text + 0xfa)));
            if (_f.letter_number == 0x48) {
                DAT_006b7420 = staff_kind;
                switch (staff_kind) {
                case 4:
                    DAT_006b7578 = (char)designers[page_choice_1].team;
                    break;
                case 5:
                    DAT_006b7578 = (char)engineers[page_choice_1].team;
                    break;
                case 6:
                    DAT_006b7578 = (char)mechanics[page_choice_1].team;
                    break;
                case 7:
                    DAT_006b7578 = (char)commercial_managers[page_choice_1].team;
                    break;
                }
                show_illegal_car_letter_page(_f.letter_number);
            }
        }
        else {
            FUN_004281c0();
        }
        return;
    }
}
