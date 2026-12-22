// MATCH: exact
// Oracle function at virtual address 0x0041b680.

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
extern char DAT_00715dd0[];
extern char DAT_00715dd8[];
extern char DAT_00715de0[];
extern char rating_bars[];
extern char DAT_0071cd88[];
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
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        int text_12;
        int text_13;
        int text_14;
        int text_15;
        int text_16;
        int text_17;
        int text_18;
        int text_19;
        int text_20;
        int text_21;
        int text_22;
        int text_23;
        int text_24;
        int text_25;
        int text_26;
        int text_27;
        int text_28;
        int text_29;
        int text_30;
        int text_31;
        int text_32;
        int local_3c;
        int local_38;
        int x;
        char text_33[20];
        int x_2;
        int local_18;
        int x_3;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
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
    LoadStringA(app_instance, 0x268a, (int)text_buffer, 0xff);
    _f.text_32 = (int)text_buffer;
    _f.x_3 = draw_panel_text(_f.text_32, _f.x_2, 0x4b, 4, 0xb) + 0xa;
    LoadStringA(app_instance, 0x268c, (int)text_buffer, 0xff);
    _f.text_31 = (int)text_buffer;
    _f.local_8 = draw_panel_text(_f.text_31, _f.x_2, 0x69, 0, 0xc1);
    LoadStringA(app_instance, 0x268b, (int)text_buffer, 0xff);
    _f.text_30 = (int)text_buffer;
    _f.local_4 = draw_panel_text(_f.text_30, _f.x_2, 0x76, 0, 0xc1);
    LoadStringA(app_instance, 0x268d, (int)text_buffer, 0xff);
    _f.text_29 = (int)text_buffer;
    _f.local_c = draw_panel_text(_f.text_29, _f.x_2, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268e, (int)text_buffer, 0xff);
    _f.text_28 = (int)text_buffer;
    _f.local_10 = draw_panel_text(_f.text_28, 0x64, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268f, (int)text_buffer, 0xff);
    _f.text_27 = (int)text_buffer;
    draw_panel_text(_f.text_27, _f.x_2, 0x9b, 0, 0xc1);
    LoadStringA(app_instance, 0x2690, (int)text_buffer, 0xff);
    _f.text_26 = (int)text_buffer;
    draw_panel_text(_f.text_26, 0x97, 0x9b, 0, 0xc1);
    LoadStringA(app_instance, 0x2691, (int)text_buffer, 0xff);
    _f.text_25 = (int)text_buffer;
    _f.local_18 = draw_panel_text(_f.text_25, _f.x_2, 0xb4, 0, 0xc1);
    if (staff_kind == 7) {
        draw_sponsorship_share_label();
    }
    else {
        LoadStringA(app_instance, 0x2692, (int)text_buffer, 0xff);
        _f.text_24 = (int)text_buffer;
        draw_panel_text(_f.text_24, _f.local_18 + 5, 0xb4, 0, 0x64);
        LoadStringA(app_instance, 0x2693, (int)text_buffer, 0xff);
        _f.text_23 = (int)text_buffer;
        draw_panel_text(_f.text_23, _f.local_18 + 5, 0xc8, 0, 0x64);
    }
    LoadStringA(app_instance, 0x2694, (int)text_buffer, 0xff);
    _f.text_22 = (int)text_buffer;
    draw_panel_text(_f.text_22, _f.x_2, 0xec, 0, 0xc1);
    LoadStringA(app_instance, 0x2695, (int)text_buffer, 0xff);
    _f.text_21 = (int)text_buffer;
    draw_panel_text(_f.text_21, 0x8c, 0xec, 0, 0xc1);
    LoadStringA(app_instance, 0x2696, (int)text_buffer, 0xff);
    _f.text_20 = (int)text_buffer;
    draw_panel_text(_f.text_20, _f.x_2, 0xfd, 0, 0x64);
    LoadStringA(app_instance, 0x2697, (int)text_buffer, 0xff);
    _f.text_19 = (int)text_buffer;
    draw_panel_text(_f.text_19, 0x75, 0xfd, 0, 0x64);
    LoadStringA(app_instance, 0x268f, (int)text_buffer, 0xff);
    _f.text_18 = (int)text_buffer;
    draw_panel_text(_f.text_18, 0xe9, 0xfd, 0, 0x64);
    LoadStringA(app_instance, 0x2698, (int)text_buffer, 0xff);
    _f.text_17 = (int)text_buffer;
    draw_panel_text(_f.text_17, _f.x_2, 0x111, 0, 0xc1);
    LoadStringA(app_instance, 0x2699, (int)text_buffer, 0xff);
    _f.text_16 = (int)text_buffer;
    draw_panel_text(_f.text_16, _f.x_2, 0x126, 0, 0xc1);
    LoadStringA(app_instance, 0x269a, (int)text_buffer, 0xff);
    _f.text_15 = (int)text_buffer;
    draw_panel_text(_f.text_15, _f.x_2, 0x13b, 0, 0xc1);
    LoadStringA(app_instance, 0x269b, (int)text_buffer, 0xff);
    _f.text_14 = (int)text_buffer;
    draw_panel_text(_f.text_14, _f.x_2, 0x150, 0, 0xc1);
    LoadStringA(app_instance, 0x269c, (int)text_buffer, 0xff);
    _f.text_13 = (int)text_buffer;
    draw_panel_text(_f.text_13, _f.x_2, 0x164, 0, 0xc1);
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
        draw_number(designers[page_subject].age, _f.local_c + 5, 0x83, 0);
        draw_text(*(int *)(rating_bars + (char)designers[page_subject].ability * 4), _f.local_10 + 5, 0x83, 0);
        draw_text((int)(designer_names + (char)designers[page_subject].id * 0x14), _f.local_8 + 5, 0x69, 0);
        LoadStringA(app_instance, 0x1928, (int)text_buffer, 0xff);
        _f.text_12 = (int)text_buffer;
        draw_text(_f.text_12, _f.local_4 + 5, 0x76, 0);
        LoadStringA(app_instance, 0x3af7, (int)text_buffer, 0xff);
        _f.text_11 = (int)text_buffer;
        draw_text(_f.text_11, _f.x_3, 0x4b, 6);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x192a, (int)text_buffer, 0xff);
        _f.text_10 = (int)text_buffer;
        _f.x = draw_text(_f.text_10, _f.x_2, 0x178, 0);
        draw_text(*(int *)(DAT_0071cd88 + designers[page_subject].morale * 4), _f.x + 5, 0x177, 0);
        break;
    case 5:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, engineers[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, engineers[page_subject].race_bonus, 0x21, 0);
        draw_offer_bar(0xd7, 0xc8, 0x46, 0xe, engineers[page_subject].championship_bonus, 0x27, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, engineers[page_subject].salary, 0x1e, 0);
        sprintf((int)_f.text_33, (int)DAT_00715dd0, engineers[page_subject].contract_left, engineers[page_subject].contract_length);
        draw_text((int)_f.text_33, 0x109, 0x9b, 0);
        draw_grouped_number(engineers[page_subject].race_bonus, 0xdc, 0xb5, 0);
        draw_grouped_number(engineers[page_subject].championship_bonus, 0xdc, 0xc9, 0);
        draw_grouped_number(engineers[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(engineers[page_subject].age, _f.local_c + 5, 0x83, 0);
        draw_text(*(int *)(rating_bars + (char)engineers[page_subject].ability * 4), _f.local_10 + 5, 0x83, 0);
        draw_text((int)(engineer_names + (char)engineers[page_subject].id * 0x14), _f.local_8 + 5, 0x69, 0);
        LoadStringA(app_instance, 0x192b, (int)text_buffer, 0xff);
        _f.text_9 = (int)text_buffer;
        draw_text(_f.text_9, _f.local_4 + 5, 0x76, 0);
        LoadStringA(app_instance, 0x3af9, (int)text_buffer, 0xff);
        _f.text_8 = (int)text_buffer;
        draw_text(_f.text_8, _f.x_3, 0x4b, 6);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x192a, (int)text_buffer, 0xff);
        _f.text_7 = (int)text_buffer;
        _f.x = draw_text(_f.text_7, _f.x_2, 0x178, 0);
        draw_text(*(int *)(DAT_0071cd88 + engineers[page_subject].morale * 4), _f.x + 5, 0x177, 0);
        break;
    case 7:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, commercial_managers[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, commercial_managers[page_subject].commission, 0x21, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, commercial_managers[page_subject].salary, 0x1e, 0);
        sprintf((int)_f.text_33, (int)DAT_00715dd8, commercial_managers[page_subject].contract_left, commercial_managers[page_subject].contract_length);
        draw_text((int)_f.text_33, 0x109, 0x9b, 0);
        draw_grouped_number(commercial_managers[page_subject].commission, 0xdc, 0xb5, 0);
        draw_grouped_number(commercial_managers[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(commercial_managers[page_subject].age, _f.local_c + 5, 0x83, 0);
        draw_text(*(int *)(rating_bars + (char)commercial_managers[page_subject].ability * 4), _f.local_10 + 5, 0x83, 0);
        draw_text((int)(commercial_manager_names + (char)commercial_managers[page_subject].id * 0x14), _f.local_8 + 5, 0x69, 0);
        LoadStringA(app_instance, 0x192e, (int)text_buffer, 0xff);
        _f.text_6 = (int)text_buffer;
        draw_text(_f.text_6, _f.local_4 + 5, 0x76, 0);
        LoadStringA(app_instance, 0x3afa, (int)text_buffer, 0xff);
        _f.text_5 = (int)text_buffer;
        draw_text(_f.text_5, _f.x_3, 0x4b, 6);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x192a, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        _f.x = draw_text(_f.text_4, _f.x_2, 0x178, 0);
        draw_text(*(int *)(DAT_0071cd88 + commercial_managers[page_subject].morale * 4), _f.x + 5, 0x177, 0);
        break;
    case 6:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, mechanics[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, mechanics[page_subject].race_bonus, 0x21, 0);
        draw_offer_bar(0xd7, 0xc8, 0x46, 0xe, mechanics[page_subject].championship_bonus, 0x27, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, mechanics[page_subject].salary, 0x1e, 0);
        sprintf((int)_f.text_33, (int)DAT_00715de0, mechanics[page_subject].contract_left, mechanics[page_subject].contract_length);
        draw_text((int)_f.text_33, 0x109, 0x9b, 0);
        draw_grouped_number(mechanics[page_subject].race_bonus, 0xdc, 0xb5, 0);
        draw_grouped_number(mechanics[page_subject].championship_bonus, 0xdc, 0xc9, 0);
        draw_grouped_number(mechanics[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(mechanics[page_subject].age, _f.local_c + 5, 0x83, 0);
        draw_text(*(int *)(rating_bars + (char)mechanics[page_subject].ability * 4), _f.local_10 + 5, 0x83, 0);
        draw_text((int)(mechanic_names + (char)mechanics[page_subject].id * 0x14), _f.local_8 + 5, 0x69, 0);
        LoadStringA(app_instance, 0x1931, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        draw_text(_f.text_3, _f.local_4 + 5, 0x76, 0);
        LoadStringA(app_instance, 0x3af8, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_text(_f.text_2, _f.x_3, 0x4b, 6);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x192a, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        _f.x = draw_text(_f.text, _f.x_2, 0x178, 0);
        draw_text(*(int *)(DAT_0071cd88 + mechanics[page_subject].morale * 4), _f.x + 5, 0x177, 0);
        break;
    }
    draw_negotiation_strip();
    draw_assistant_counts(0);
    draw_department_wages(0);
}
