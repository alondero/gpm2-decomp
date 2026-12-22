// MATCH: exact
// Oracle function at virtual address 0x00459110.

extern short page_context;
extern char DAT_00692f74[];
extern char DAT_00692f78[];
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_0069f050[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int DAT_006f7378;
extern unsigned char DAT_0071505c;
extern char DAT_00717958[];
extern char DAT_0071e6f8[];
extern int draw_text();
extern int text_width();
extern int draw_picture();
extern int draw_page_background();
extern int FUN_00454370();
extern int FUN_00459650();
extern int FUN_0045a1d0();
extern int FUN_004654a0();
extern int draw_bar();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_driver_aids_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_98;
        int local_94;
        int local_90;
        int local_8c;
        char local_88;
        char pad_1[3];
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
        char local_44;
        char local_43;
        char pad_2[2];
        char local_40[12];
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_84 = 0;
    _f.local_4 = 0;
    _f.local_34 = 0x87;
    _f.local_30 = 0x12c;
    _f.local_2c = 0x1d1;
    _f.local_28 = 0x87;
    _f.local_24 = 0x12c;
    _f.local_20 = 0x1d1;
    _f.local_1c = 0x87;
    _f.local_18 = 0x12c;
    _f.local_14 = 0x1d1;
    _f.local_74 = 0x78;
    _f.local_70 = 0x78;
    _f.local_6c = 0x78;
    _f.local_68 = 0xd7;
    _f.local_64 = 0xd7;
    _f.local_60 = 0xd7;
    _f.local_5c = 0x136;
    _f.local_58 = 0x136;
    _f.local_54 = 0x136;
    _f.local_50 = 0;
    _f.local_44 = 0;
    _f.local_43 = 0;
    draw_page_background(0xa);
    FUN_004654a0();
    text_colour = 0xe0;
    FUN_0045a1d0(page_choice_1, page_choice_2, 0xf, 0x31, 0);
    _f.local_7c = 5;
    for (; _f.local_84 < 9; _f.local_84++) {
        text_colour = 0xb;
        _f.local_8 = *(int *)((char *)&_f.local_34 + _f.local_84 * 4) + 0x1e;
        draw_text(*(int *)(DAT_0071e6f8 + _f.local_84 * 4), _f.local_8 - (text_width(*(int *)(DAT_0071e6f8 + _f.local_84 * 4), 0) >> 1), *(int *)((char *)&_f.local_74 + _f.local_84 * 4) - 0x12, 0);
        if (player_team == page_choice_1 || DAT_0071505c != 0 || page_context == 6) {
            _f.local_80 = *(unsigned char *)(DAT_0069f050 + _f.local_84 + page_choice_1 * 0xe78);
            LoadStringA(app_instance, 0x23a4, (int)text_buffer, 0xff);
            _f.local_94 = (int)text_buffer;
            sprintf((int)_f.local_40, _f.local_94, _f.local_80 / 0xa);
        }
        else {
            strcpy((int)_f.local_40, (int)DAT_00717958);
            _f.local_80 = 0x64;
            _f.local_78 = *(int *)((char *)&_f.local_74 + _f.local_84 * 4) + 0x2f;
            _f.local_4c = *(unsigned char *)(DAT_0069f050 + _f.local_84 + page_choice_1 * 0xe78);
            _f.local_48 = *(unsigned char *)(DAT_0069f050 + _f.local_84 + player_team * 0xe78);
            if ((_f.local_48 + 0) == _f.local_4c) {
                _f.local_44 = 0x3d;
            }
            else {
                if ((_f.local_48 + 0) < _f.local_4c) {
                    _f.local_44 = 0x2b;
                }
                else {
                    if ((_f.local_48 + 0) > _f.local_4c) {
                        _f.local_44 = 0x2d;
                    }
                }
            }
            _f.local_10 = text_width((int)&_f.local_44, _f.local_4);
            _f.local_c = text_colour;
            text_colour = 0xa;
            draw_text((int)&_f.local_44, (_f.local_8 - 0x28 - (_f.local_10 + 2)) + 1, _f.local_78, _f.local_4);
            draw_text((int)&_f.local_44, _f.local_8 + 0x2b, _f.local_78, _f.local_4);
            text_colour = 0xe0;
            draw_text((int)&_f.local_44, _f.local_8 - 0x28 - (_f.local_10 + 2), _f.local_78 - 1, _f.local_4);
            draw_text((int)&_f.local_44, _f.local_8 + 0x2a, _f.local_78 - 1, _f.local_4);
            text_colour = (char)_f.local_c;
        }
        draw_bar(_f.local_8 - 0x24, *(int *)((char *)&_f.local_74 + _f.local_84 * 4) + 0x2f, 0x46, 0xc, _f.local_80, 0x64, 4);
        draw_text((int)_f.local_40, _f.local_8 - (text_width((int)_f.local_40, 0) >> 1), *(int *)((char *)&_f.local_74 + _f.local_84 * 4) + 0x2e, 0);
        FUN_00459650(_f.local_84, 0);
        if (page_context == 6) {
            _f.local_90 = *(unsigned char *)(DAT_0069f050 + _f.local_84 + page_choice_1 * 0xe78);
            _f.local_8c = *(unsigned char *)(DAT_0069f050 + _f.local_84 + player_team * 0xe78);
            if ((_f.local_8c + 0) < _f.local_90) {
                _f.local_88 = 0;
            }
            else {
                if ((_f.local_8c + 0) > _f.local_90) {
                    _f.local_88 = 1;
                }
                else {
                    _f.local_88 = 2;
                }
            }
            draw_picture(_f.local_88, *(int *)(DAT_00692f74 + (_f.local_7c << 6)) + 0x46, *(int *)(DAT_00692f78 + (_f.local_7c << 6)) + 0x2d, 0x10, 0x10, DAT_006f7378 + 0x9060);
            _f.local_7c++;
        }
    }
    if (page_context != 6) {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x1a21, (int)text_buffer, 0xff);
        _f.local_98 = (int)text_buffer;
        draw_text(_f.local_98, 0xf5, 0x184, 0);
    }
    if (page_context != 6) {
        FUN_00454370(0);
    }
}
