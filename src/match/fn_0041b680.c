// MATCH: exact
// Oracle function at virtual address 0x0041b680.

#include "staff.h"

extern char mechanic_names[];
extern char engineer_names[];
extern char designer_names[];
extern char commercial_manager_names[];
extern char text_buffer[];
extern char text_colour;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern int app_instance;
extern char DAT_00715dd0[];
extern char DAT_00715dd8[];
extern char DAT_00715de0[];
extern char DAT_00716050[];
extern char DAT_0071cd88[];
extern int draw_number();
extern int FUN_00403830();
extern int draw_text();
extern int draw_panel_text();
extern int draw_page_background();
extern int FUN_0041db30();
extern int FUN_0041dcd0();
extern int FUN_00422870();
extern int FUN_004253d0();
extern int FUN_00429f90();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_0041b680(void)
{
#pragma pack(push, 1)
    struct {
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        int local_90;
        int local_8c;
        int local_88;
        int local_84;
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        int local_64;
        int local_60;
        int local_5c;
        int local_58;
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        char local_30[20];
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_3c = 0;
    _f.local_1c = 0x26;
    _f.local_38 = 0;
    text_colour = 0xb;
    switch (DAT_006e9328) {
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
    _f.local_40 = (int)text_buffer;
    _f.local_14 = draw_panel_text(_f.local_40, _f.local_1c, 0x4b, 4, 0xb) + 0xa;
    LoadStringA(app_instance, 0x268c, (int)text_buffer, 0xff);
    _f.local_44 = (int)text_buffer;
    _f.local_8 = draw_panel_text(_f.local_44, _f.local_1c, 0x69, 0, 0xc1);
    LoadStringA(app_instance, 0x268b, (int)text_buffer, 0xff);
    _f.local_48 = (int)text_buffer;
    _f.local_4 = draw_panel_text(_f.local_48, _f.local_1c, 0x76, 0, 0xc1);
    LoadStringA(app_instance, 0x268d, (int)text_buffer, 0xff);
    _f.local_4c = (int)text_buffer;
    _f.local_c = draw_panel_text(_f.local_4c, _f.local_1c, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268e, (int)text_buffer, 0xff);
    _f.local_50 = (int)text_buffer;
    _f.local_10 = draw_panel_text(_f.local_50, 0x64, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268f, (int)text_buffer, 0xff);
    _f.local_54 = (int)text_buffer;
    draw_panel_text(_f.local_54, _f.local_1c, 0x9b, 0, 0xc1);
    LoadStringA(app_instance, 0x2690, (int)text_buffer, 0xff);
    _f.local_58 = (int)text_buffer;
    draw_panel_text(_f.local_58, 0x97, 0x9b, 0, 0xc1);
    LoadStringA(app_instance, 0x2691, (int)text_buffer, 0xff);
    _f.local_5c = (int)text_buffer;
    _f.local_18 = draw_panel_text(_f.local_5c, _f.local_1c, 0xb4, 0, 0xc1);
    if (DAT_006e9328 == 7) {
        FUN_00422870();
    }
    else {
        LoadStringA(app_instance, 0x2692, (int)text_buffer, 0xff);
        _f.local_60 = (int)text_buffer;
        draw_panel_text(_f.local_60, _f.local_18 + 5, 0xb4, 0, 0x64);
        LoadStringA(app_instance, 0x2693, (int)text_buffer, 0xff);
        _f.local_64 = (int)text_buffer;
        draw_panel_text(_f.local_64, _f.local_18 + 5, 0xc8, 0, 0x64);
    }
    LoadStringA(app_instance, 0x2694, (int)text_buffer, 0xff);
    _f.local_68 = (int)text_buffer;
    draw_panel_text(_f.local_68, _f.local_1c, 0xec, 0, 0xc1);
    LoadStringA(app_instance, 0x2695, (int)text_buffer, 0xff);
    _f.local_6c = (int)text_buffer;
    draw_panel_text(_f.local_6c, 0x8c, 0xec, 0, 0xc1);
    LoadStringA(app_instance, 0x2696, (int)text_buffer, 0xff);
    _f.local_70 = (int)text_buffer;
    draw_panel_text(_f.local_70, _f.local_1c, 0xfd, 0, 0x64);
    LoadStringA(app_instance, 0x2697, (int)text_buffer, 0xff);
    _f.local_74 = (int)text_buffer;
    draw_panel_text(_f.local_74, 0x75, 0xfd, 0, 0x64);
    LoadStringA(app_instance, 0x268f, (int)text_buffer, 0xff);
    _f.local_78 = (int)text_buffer;
    draw_panel_text(_f.local_78, 0xe9, 0xfd, 0, 0x64);
    LoadStringA(app_instance, 0x2698, (int)text_buffer, 0xff);
    _f.local_7c = (int)text_buffer;
    draw_panel_text(_f.local_7c, _f.local_1c, 0x111, 0, 0xc1);
    LoadStringA(app_instance, 0x2699, (int)text_buffer, 0xff);
    _f.local_80 = (int)text_buffer;
    draw_panel_text(_f.local_80, _f.local_1c, 0x126, 0, 0xc1);
    LoadStringA(app_instance, 0x269a, (int)text_buffer, 0xff);
    _f.local_84 = (int)text_buffer;
    draw_panel_text(_f.local_84, _f.local_1c, 0x13b, 0, 0xc1);
    LoadStringA(app_instance, 0x269b, (int)text_buffer, 0xff);
    _f.local_88 = (int)text_buffer;
    draw_panel_text(_f.local_88, _f.local_1c, 0x150, 0, 0xc1);
    LoadStringA(app_instance, 0x269c, (int)text_buffer, 0xff);
    _f.local_8c = (int)text_buffer;
    draw_panel_text(_f.local_8c, _f.local_1c, 0x164, 0, 0xc1);
    text_colour = 0xb;
    switch (DAT_006e9328) {
    case 4:
        FUN_004253d0(0x105, 0x9b, 0x18, 0xe, designers[DAT_006e8b04].contract_length, 0x24, 0);
        FUN_004253d0(0xd7, 0xb5, 0x46, 0xe, designers[DAT_006e8b04].race_bonus, 0x21, 0);
        FUN_004253d0(0xd7, 0xc8, 0x46, 0xe, designers[DAT_006e8b04].championship_bonus, 0x27, 0);
        FUN_004253d0(0x50, 0x9b, 0x3c, 0xe, designers[DAT_006e8b04].salary, 0x1e, 0);
        sprintf((int)_f.local_30, "%d / %d", designers[DAT_006e8b04].contract_left, designers[DAT_006e8b04].contract_length);
        draw_text((int)_f.local_30, 0x109, 0x9b, 0);
        FUN_00403830(designers[DAT_006e8b04].race_bonus, 0xdc, 0xb5, 0);
        FUN_00403830(designers[DAT_006e8b04].championship_bonus, 0xdc, 0xc9, 0);
        FUN_00403830(designers[DAT_006e8b04].salary, 0x54, 0x9b, 0);
        draw_number(designers[DAT_006e8b04].age, _f.local_c + 5, 0x83, 0);
        draw_text(*(int *)(DAT_00716050 + (char)designers[DAT_006e8b04].ability * 4), _f.local_10 + 5, 0x83, 0);
        draw_text((int)(designer_names + (char)designers[DAT_006e8b04].id * 0x14), _f.local_8 + 5, 0x69, 0);
        LoadStringA(app_instance, 0x1928, (int)text_buffer, 0xff);
        _f.local_90 = (int)text_buffer;
        draw_text(_f.local_90, _f.local_4 + 5, 0x76, 0);
        LoadStringA(app_instance, 0x3af7, (int)text_buffer, 0xff);
        _f.local_94 = (int)text_buffer;
        draw_text(_f.local_94, _f.local_14, 0x4b, 6);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x192a, (int)text_buffer, 0xff);
        _f.local_98 = (int)text_buffer;
        _f.local_34 = draw_text(_f.local_98, _f.local_1c, 0x178, 0);
        draw_text(*(int *)(DAT_0071cd88 + designers[DAT_006e8b04].morale * 4), _f.local_34 + 5, 0x177, 0);
        break;
    case 5:
        FUN_004253d0(0x105, 0x9b, 0x18, 0xe, engineers[DAT_006e8b04].contract_length, 0x24, 0);
        FUN_004253d0(0xd7, 0xb5, 0x46, 0xe, engineers[DAT_006e8b04].race_bonus, 0x21, 0);
        FUN_004253d0(0xd7, 0xc8, 0x46, 0xe, engineers[DAT_006e8b04].championship_bonus, 0x27, 0);
        FUN_004253d0(0x50, 0x9b, 0x3c, 0xe, engineers[DAT_006e8b04].salary, 0x1e, 0);
        sprintf((int)_f.local_30, (int)DAT_00715dd0, engineers[DAT_006e8b04].contract_left, engineers[DAT_006e8b04].contract_length);
        draw_text((int)_f.local_30, 0x109, 0x9b, 0);
        FUN_00403830(engineers[DAT_006e8b04].race_bonus, 0xdc, 0xb5, 0);
        FUN_00403830(engineers[DAT_006e8b04].championship_bonus, 0xdc, 0xc9, 0);
        FUN_00403830(engineers[DAT_006e8b04].salary, 0x54, 0x9b, 0);
        draw_number(engineers[DAT_006e8b04].age, _f.local_c + 5, 0x83, 0);
        draw_text(*(int *)(DAT_00716050 + (char)engineers[DAT_006e8b04].ability * 4), _f.local_10 + 5, 0x83, 0);
        draw_text((int)(engineer_names + (char)engineers[DAT_006e8b04].id * 0x14), _f.local_8 + 5, 0x69, 0);
        LoadStringA(app_instance, 0x192b, (int)text_buffer, 0xff);
        _f.local_9c = (int)text_buffer;
        draw_text(_f.local_9c, _f.local_4 + 5, 0x76, 0);
        LoadStringA(app_instance, 0x3af9, (int)text_buffer, 0xff);
        _f.local_a0 = (int)text_buffer;
        draw_text(_f.local_a0, _f.local_14, 0x4b, 6);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x192a, (int)text_buffer, 0xff);
        _f.local_a4 = (int)text_buffer;
        _f.local_34 = draw_text(_f.local_a4, _f.local_1c, 0x178, 0);
        draw_text(*(int *)(DAT_0071cd88 + engineers[DAT_006e8b04].morale * 4), _f.local_34 + 5, 0x177, 0);
        break;
    case 7:
        FUN_004253d0(0x105, 0x9b, 0x18, 0xe, commercial_managers[DAT_006e8b04].contract_length, 0x24, 0);
        FUN_004253d0(0xd7, 0xb5, 0x46, 0xe, commercial_managers[DAT_006e8b04].commission, 0x21, 0);
        FUN_004253d0(0x50, 0x9b, 0x3c, 0xe, commercial_managers[DAT_006e8b04].salary, 0x1e, 0);
        sprintf((int)_f.local_30, (int)DAT_00715dd8, commercial_managers[DAT_006e8b04].contract_left, commercial_managers[DAT_006e8b04].contract_length);
        draw_text((int)_f.local_30, 0x109, 0x9b, 0);
        FUN_00403830(commercial_managers[DAT_006e8b04].commission, 0xdc, 0xb5, 0);
        FUN_00403830(commercial_managers[DAT_006e8b04].salary, 0x54, 0x9b, 0);
        draw_number(commercial_managers[DAT_006e8b04].age, _f.local_c + 5, 0x83, 0);
        draw_text(*(int *)(DAT_00716050 + (char)commercial_managers[DAT_006e8b04].ability * 4), _f.local_10 + 5, 0x83, 0);
        draw_text((int)(commercial_manager_names + (char)commercial_managers[DAT_006e8b04].id * 0x14), _f.local_8 + 5, 0x69, 0);
        LoadStringA(app_instance, 0x192e, (int)text_buffer, 0xff);
        _f.local_a8 = (int)text_buffer;
        draw_text(_f.local_a8, _f.local_4 + 5, 0x76, 0);
        LoadStringA(app_instance, 0x3afa, (int)text_buffer, 0xff);
        _f.local_ac = (int)text_buffer;
        draw_text(_f.local_ac, _f.local_14, 0x4b, 6);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x192a, (int)text_buffer, 0xff);
        _f.local_b0 = (int)text_buffer;
        _f.local_34 = draw_text(_f.local_b0, _f.local_1c, 0x178, 0);
        draw_text(*(int *)(DAT_0071cd88 + commercial_managers[DAT_006e8b04].morale * 4), _f.local_34 + 5, 0x177, 0);
        break;
    case 6:
        FUN_004253d0(0x105, 0x9b, 0x18, 0xe, mechanics[DAT_006e8b04].contract_length, 0x24, 0);
        FUN_004253d0(0xd7, 0xb5, 0x46, 0xe, mechanics[DAT_006e8b04].race_bonus, 0x21, 0);
        FUN_004253d0(0xd7, 0xc8, 0x46, 0xe, mechanics[DAT_006e8b04].championship_bonus, 0x27, 0);
        FUN_004253d0(0x50, 0x9b, 0x3c, 0xe, mechanics[DAT_006e8b04].salary, 0x1e, 0);
        sprintf((int)_f.local_30, (int)DAT_00715de0, mechanics[DAT_006e8b04].contract_left, mechanics[DAT_006e8b04].contract_length);
        draw_text((int)_f.local_30, 0x109, 0x9b, 0);
        FUN_00403830(mechanics[DAT_006e8b04].race_bonus, 0xdc, 0xb5, 0);
        FUN_00403830(mechanics[DAT_006e8b04].championship_bonus, 0xdc, 0xc9, 0);
        FUN_00403830(mechanics[DAT_006e8b04].salary, 0x54, 0x9b, 0);
        draw_number(mechanics[DAT_006e8b04].age, _f.local_c + 5, 0x83, 0);
        draw_text(*(int *)(DAT_00716050 + (char)mechanics[DAT_006e8b04].ability * 4), _f.local_10 + 5, 0x83, 0);
        draw_text((int)(mechanic_names + (char)mechanics[DAT_006e8b04].id * 0x14), _f.local_8 + 5, 0x69, 0);
        LoadStringA(app_instance, 0x1931, (int)text_buffer, 0xff);
        _f.local_b4 = (int)text_buffer;
        draw_text(_f.local_b4, _f.local_4 + 5, 0x76, 0);
        LoadStringA(app_instance, 0x3af8, (int)text_buffer, 0xff);
        _f.local_b8 = (int)text_buffer;
        draw_text(_f.local_b8, _f.local_14, 0x4b, 6);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x192a, (int)text_buffer, 0xff);
        _f.local_bc = (int)text_buffer;
        _f.local_34 = draw_text(_f.local_bc, _f.local_1c, 0x178, 0);
        draw_text(*(int *)(DAT_0071cd88 + mechanics[DAT_006e8b04].morale * 4), _f.local_34 + 5, 0x177, 0);
        break;
    }
    FUN_00429f90();
    FUN_0041db30(0);
    FUN_0041dcd0(0);
}
