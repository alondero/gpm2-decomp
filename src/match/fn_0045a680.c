// MATCH: exact
// Oracle function at virtual address 0x0045a680.

#include "part.h"
#include "team.h"

extern short page_context;
extern int DAT_006909e0;
extern int page_choice_3;
extern char newest_legal_part[];
extern char tick_cross_pictures[];
extern short player_team;
extern int graphics_buffer;
extern char team_bar_shown;
extern char DAT_007176c8[];
extern char DAT_00717974[];
extern int load_file();
extern int load_file_block();
extern int draw_bevel();
extern int draw_picture();
extern int draw_see_through_picture();
extern int load_backdrop();
extern int draw_part_shelf_message();
extern int sprintf();

void draw_part_shelf_panel(void)
{
#pragma pack(push, 1)
    struct {
        int shade;
        int local_80;
        int local_7c;
        int part;
        int local_74;
        char local_70;
        char local_6f;
        char local_6e;
        char local_6d;
        char local_6c;
        char local_6b;
        char local_6a;
        char local_69;
        char local_68;
        char local_67;
        char local_66;
        char local_65;
        char local_64;
        char local_63;
        char local_62;
        char local_61;
        int top;
        int left;
        char local_58;
        char local_57;
        char local_56;
        char local_55;
        char local_54;
        char local_53;
        char local_52;
        char local_51;
        char local_50;
        char local_4f;
        char local_4e;
        char local_4d;
        char local_4c;
        char local_4b;
        char local_4a;
        char local_49;
        char local_48;
        char local_47;
        char local_46;
        char local_45;
        char local_44;
        char local_43;
        char local_42;
        char local_41;
        char local_40;
        char local_3f;
        char local_3e;
        char local_3d;
        char local_3c;
        char local_3b;
        char local_3a;
        char local_39;
        char name[52];
        int part_owned;
    } _f;
#pragma pack(pop)

    _f.part = 0;
    _f.local_80 = 0;
    _f.part_owned = (int)(teams[player_team].part_owned[page_choice_3]);
    _f.local_70 = 0;
    _f.local_6f = 0;
    _f.local_6e = 0;
    _f.local_6d = 0;
    _f.local_6c = 1;
    _f.local_6b = 1;
    _f.local_6a = 1;
    _f.local_69 = 1;
    _f.local_68 = 2;
    _f.local_67 = 2;
    _f.local_66 = 2;
    _f.local_65 = 2;
    _f.local_64 = 2;
    _f.local_63 = 2;
    _f.local_62 = 2;
    _f.local_61 = 2;
    _f.local_48 = 3;
    _f.local_47 = 3;
    _f.local_46 = 3;
    _f.local_45 = 3;
    _f.local_44 = 4;
    _f.local_43 = 4;
    _f.local_42 = 4;
    _f.local_41 = 4;
    _f.local_40 = 4;
    _f.local_3f = 4;
    _f.local_3e = 4;
    _f.local_3d = 4;
    _f.local_3c = 4;
    _f.local_3b = 4;
    _f.local_3a = 4;
    _f.local_39 = 4;
    _f.local_58 = 4;
    _f.local_57 = 4;
    _f.local_56 = 4;
    _f.local_55 = 4;
    _f.local_54 = 5;
    _f.local_53 = 5;
    _f.local_52 = 5;
    _f.local_51 = 5;
    _f.local_50 = 6;
    _f.local_4f = 6;
    _f.local_4e = 6;
    _f.local_4d = 6;
    _f.local_4c = 6;
    _f.local_4b = 6;
    _f.local_4a = 6;
    _f.local_49 = 6;
    load_backdrop("shelves.pcx", 0x34);
    if (page_context != 5 && page_context != 7) {
        team_bar_shown = 1;
    }
    sprintf((int)_f.name, (int)DAT_00717974, page_choice_3);
    load_file((int)_f.name, graphics_buffer, 0xa500);
    for (; _f.part < 0x10; _f.part++) {
        if (*(unsigned char *)(_f.part_owned) >= 8) {
            _f.local_7c = *(unsigned char *)(_f.part_owned) - 8;
        }
        else {
            _f.local_7c = *(unsigned char *)(_f.part_owned);
        }
        if (parts[(page_choice_3 << 4) + _f.part].cost >= 0 && *(unsigned char *)(_f.part_owned) != 0x10) {
            if (((&DAT_006909e0)[0] + 0) == _f.part) {
                _f.local_74 = 0xb;
                _f.shade = 0;
            }
            else {
                _f.local_74 = 0xa;
                _f.shade = 0x700;
            }
            _f.top = *(unsigned char *)((char *)&_f.local_58 + _f.part) + ((int *)DAT_007176c8)[_f.part >> 2];
            _f.left = *(unsigned char *)((char *)&_f.local_48 + _f.part) + (_f.part & 3) * 0x45 + 0xb6;
            draw_see_through_picture(_f.local_7c * 2, _f.left, _f.top, 0x3c, 0x2c, graphics_buffer, _f.shade);
            draw_bevel(_f.left, _f.top, _f.left + 0x3c, _f.top + 0x2c, _f.local_74, _f.local_74, 0);
        }
        _f.part_owned++;
        if (*(unsigned char *)(_f.part_owned) >= 8 && _f.local_80 == 0) {
            load_file_block((int)_f.name, graphics_buffer, 0xa500, 1);
            _f.local_80 = 1;
        }
    }
    for (_f.part = 0; _f.part < 0x10; _f.part++) {
        if (parts[(page_choice_3 << 4) + _f.part].cost >= 0 && teams[player_team].part_owned[page_choice_3][_f.part] != 0x10 && *(char *)(newest_legal_part + page_choice_3) < _f.part) {
            _f.left = *(unsigned char *)((char *)&_f.local_48 + _f.part) + (_f.part & 3) * 0x45 + 0xb6;
            _f.top = *(unsigned char *)((char *)&_f.local_58 + _f.part) + ((int *)DAT_007176c8)[_f.part >> 2];
            draw_picture(2, _f.left + 0xf, _f.top + 9, 0x28, 0x24, (int)tick_cross_pictures);
        }
    }
    draw_part_shelf_message(0, 0);
}
