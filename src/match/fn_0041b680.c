// MATCH: exact
// Oracle function at virtual address 0x0041b680.

#include "text.h"
#include "staff.h"

extern char mechanic_names[];
extern char engineer_names[];
extern char designer_names[];
extern char commercial_manager_names[];
extern char text_buffer[];
extern char text_colour;
extern int page_subject;
extern char staff_kind;
extern int app_instance;
extern char rating_bars[];
extern char morale_names[];
extern int draw_number();
extern int draw_grouped_number();
extern int draw_text();
extern int draw_panel_text();
extern int draw_page_background();
extern int draw_assistant_counts();
extern int draw_department_wages();
extern int draw_sponsorship_share_label();
extern int draw_offer_bar();
extern int draw_negotiation_strip();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_staff_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_3c;
        int local_38;
        int x;
        char text_33[20];
        int x_2;
        int x_4;
        int x_3;
        int x_5;
        int x_6;
        int x_7;
        int x_8;
    } _f;
#pragma pack(pop)

    _f.local_3c = 0;
    _f.x_2 = 0x26;
    _f.local_38 = 0;
    text_colour = 0xb;
    switch (staff_kind) {
    case 4:
        draw_page_background(2);
        break;
    case 5:
        draw_page_background(3);
        break;
    case 6:
        draw_page_background(4);
        break;
    case 7:
        draw_page_background(5);
        break;
    }
    _f.x_3 = draw_panel_text(load_text(0x268a), _f.x_2, 0x4b, 4, 0xb) + 0xa;
    _f.x_7 = draw_panel_text(load_text(0x268c), _f.x_2, 0x69, 0, 0xc1);
    _f.x_8 = draw_panel_text(load_text(0x268b), _f.x_2, 0x76, 0, 0xc1);
    _f.x_6 = draw_panel_text(load_text(0x268d), _f.x_2, 0x83, 0, 0xc1);
    _f.x_5 = draw_panel_text(load_text(0x268e), 0x64, 0x83, 0, 0xc1);
    draw_panel_text(load_text(0x268f), _f.x_2, 0x9b, 0, 0xc1);
    draw_panel_text(load_text(0x2690), 0x97, 0x9b, 0, 0xc1);
    _f.x_4 = draw_panel_text(load_text(0x2691), _f.x_2, 0xb4, 0, 0xc1);
    if (staff_kind == 7) {
        draw_sponsorship_share_label();
    }
    else {
        draw_panel_text(load_text(0x2692), _f.x_4 + 5, 0xb4, 0, 0x64);
        draw_panel_text(load_text(0x2693), _f.x_4 + 5, 0xc8, 0, 0x64);
    }
    draw_panel_text(load_text(0x2694), _f.x_2, 0xec, 0, 0xc1);
    draw_panel_text(load_text(0x2695), 0x8c, 0xec, 0, 0xc1);
    draw_panel_text(load_text(0x2696), _f.x_2, 0xfd, 0, 0x64);
    draw_panel_text(load_text(0x2697), 0x75, 0xfd, 0, 0x64);
    draw_panel_text(load_text(0x268f), 0xe9, 0xfd, 0, 0x64);
    draw_panel_text(load_text(0x2698), _f.x_2, 0x111, 0, 0xc1);
    draw_panel_text(load_text(0x2699), _f.x_2, 0x126, 0, 0xc1);
    draw_panel_text(load_text(0x269a), _f.x_2, 0x13b, 0, 0xc1);
    draw_panel_text(load_text(0x269b), _f.x_2, 0x150, 0, 0xc1);
    draw_panel_text(load_text(0x269c), _f.x_2, 0x164, 0, 0xc1);
    text_colour = 0xb;
    switch (staff_kind) {
    case 4:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, designers[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, designers[page_subject].race_bonus, 0x21, 0);
        draw_offer_bar(0xd7, 0xc8, 0x46, 0xe, designers[page_subject].championship_bonus, 0x27, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, designers[page_subject].salary, 0x1e, 0);
        sprintf((int)_f.text_33, "%d / %d", designers[page_subject].contract_left, designers[page_subject].contract_length);
        draw_text((int)_f.text_33, 0x109, 0x9b, 0);
        draw_grouped_number(designers[page_subject].race_bonus, 0xdc, 0xb5, 0);
        draw_grouped_number(designers[page_subject].championship_bonus, 0xdc, 0xc9, 0);
        draw_grouped_number(designers[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(designers[page_subject].age, _f.x_6 + 5, 0x83, 0);
        draw_text(*(int *)(rating_bars + designers[page_subject].ability * 4), _f.x_5 + 5, 0x83, 0);
        draw_text((int)(designer_names + designers[page_subject].id * 0x14), _f.x_7 + 5, 0x69, 0);
        draw_text(load_text(0x1928), _f.x_8 + 5, 0x76, 0);
        draw_text(load_text(0x3af7), _f.x_3, 0x4b, 6);
        text_colour = 0xb;
        _f.x = draw_text(load_text(0x192a), _f.x_2, 0x178, 0);
        draw_text(*(int *)(morale_names + designers[page_subject].morale * 4), _f.x + 5, 0x177, 0);
        break;
    case 5:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, engineers[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, engineers[page_subject].race_bonus, 0x21, 0);
        draw_offer_bar(0xd7, 0xc8, 0x46, 0xe, engineers[page_subject].championship_bonus, 0x27, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, engineers[page_subject].salary, 0x1e, 0);
        sprintf((int)_f.text_33, "%d / %d", engineers[page_subject].contract_left, engineers[page_subject].contract_length);
        draw_text((int)_f.text_33, 0x109, 0x9b, 0);
        draw_grouped_number(engineers[page_subject].race_bonus, 0xdc, 0xb5, 0);
        draw_grouped_number(engineers[page_subject].championship_bonus, 0xdc, 0xc9, 0);
        draw_grouped_number(engineers[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(engineers[page_subject].age, _f.x_6 + 5, 0x83, 0);
        draw_text(*(int *)(rating_bars + engineers[page_subject].ability * 4), _f.x_5 + 5, 0x83, 0);
        draw_text((int)(engineer_names + engineers[page_subject].id * 0x14), _f.x_7 + 5, 0x69, 0);
        draw_text(load_text(0x192b), _f.x_8 + 5, 0x76, 0);
        draw_text(load_text(0x3af9), _f.x_3, 0x4b, 6);
        text_colour = 0xb;
        _f.x = draw_text(load_text(0x192a), _f.x_2, 0x178, 0);
        draw_text(*(int *)(morale_names + engineers[page_subject].morale * 4), _f.x + 5, 0x177, 0);
        break;
    case 7:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, commercial_managers[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, commercial_managers[page_subject].commission, 0x21, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, commercial_managers[page_subject].salary, 0x1e, 0);
        sprintf((int)_f.text_33, "%d / %d", commercial_managers[page_subject].contract_left, commercial_managers[page_subject].contract_length);
        draw_text((int)_f.text_33, 0x109, 0x9b, 0);
        draw_grouped_number(commercial_managers[page_subject].commission, 0xdc, 0xb5, 0);
        draw_grouped_number(commercial_managers[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(commercial_managers[page_subject].age, _f.x_6 + 5, 0x83, 0);
        draw_text(*(int *)(rating_bars + commercial_managers[page_subject].ability * 4), _f.x_5 + 5, 0x83, 0);
        draw_text((int)(commercial_manager_names + commercial_managers[page_subject].id * 0x14), _f.x_7 + 5, 0x69, 0);
        draw_text(load_text(0x192e), _f.x_8 + 5, 0x76, 0);
        draw_text(load_text(0x3afa), _f.x_3, 0x4b, 6);
        text_colour = 0xb;
        _f.x = draw_text(load_text(0x192a), _f.x_2, 0x178, 0);
        draw_text(*(int *)(morale_names + commercial_managers[page_subject].morale * 4), _f.x + 5, 0x177, 0);
        break;
    case 6:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, mechanics[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, mechanics[page_subject].race_bonus, 0x21, 0);
        draw_offer_bar(0xd7, 0xc8, 0x46, 0xe, mechanics[page_subject].championship_bonus, 0x27, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, mechanics[page_subject].salary, 0x1e, 0);
        sprintf((int)_f.text_33, "%d / %d", mechanics[page_subject].contract_left, mechanics[page_subject].contract_length);
        draw_text((int)_f.text_33, 0x109, 0x9b, 0);
        draw_grouped_number(mechanics[page_subject].race_bonus, 0xdc, 0xb5, 0);
        draw_grouped_number(mechanics[page_subject].championship_bonus, 0xdc, 0xc9, 0);
        draw_grouped_number(mechanics[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(mechanics[page_subject].age, _f.x_6 + 5, 0x83, 0);
        draw_text(*(int *)(rating_bars + mechanics[page_subject].ability * 4), _f.x_5 + 5, 0x83, 0);
        draw_text((int)(mechanic_names + mechanics[page_subject].id * 0x14), _f.x_7 + 5, 0x69, 0);
        draw_text(load_text(0x1931), _f.x_8 + 5, 0x76, 0);
        draw_text(load_text(0x3af8), _f.x_3, 0x4b, 6);
        text_colour = 0xb;
        _f.x = draw_text(load_text(0x192a), _f.x_2, 0x178, 0);
        draw_text(*(int *)(morale_names + mechanics[page_subject].morale * 4), _f.x + 5, 0x177, 0);
        break;
    }
    draw_negotiation_strip();
    draw_assistant_counts(0);
    draw_department_wages(0);
}
