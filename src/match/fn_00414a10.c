// MATCH: exact
// Oracle function at virtual address 0x00414a10.

extern char no_key_action[];
extern char DAT_00414cd0[];
extern int page_choice_2;
extern char text_buffer[];
extern int page_subject;
extern int app_instance;
extern int open_panel();
extern int add_panel_control();
extern int show_panel();
extern int FUN_0042ae40();
extern int find_driver();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00414a10(void)
{
#pragma pack(push, 1)
    struct {
        int local_3c;
        int local_38;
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

    _f.local_14 = 5;
    _f.local_8 = 0xe1;
    _f.local_4 = 0x1fd7;
    _f.local_10 = 0x25;
    _f.local_c = 0xdc;
    if (page_choice_2 == 2) {
        _f.local_c += 0x20;
    }
    if (FUN_0042ae40(page_subject, page_choice_2) != 0) {
        _f.local_c += 0x20;
    }
    LoadStringA(app_instance, 0x79, (int)text_buffer, 0xff);
    _f.local_18 = (int)text_buffer;
    open_panel(_f.local_18, _f.local_8, _f.local_c, 0, (int)no_key_action, (int)DAT_00414cd0);
    LoadStringA(app_instance, 0x12f0, (int)text_buffer, 0xff);
    _f.local_1c = (int)text_buffer;
    add_panel_control(0, _f.local_1c, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    _f.local_24 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.local_24, (int)text_buffer, 0xff);
    _f.local_20 = (int)text_buffer;
    add_panel_control(0, _f.local_20, 0, _f.local_10, _f.local_14, 0x65, 1, 0, 0x200);
    _f.local_10 += 0x22;
    _f.local_2c = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.local_2c, (int)text_buffer, 0xff);
    _f.local_28 = (int)text_buffer;
    add_panel_control(0, _f.local_28, 0, _f.local_10, _f.local_14, 0x6e, 1, 0, 0x200);
    _f.local_10 += 0x22;
    _f.local_34 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.local_34, (int)text_buffer, 0xff);
    _f.local_30 = (int)text_buffer;
    add_panel_control(0, _f.local_30, 0, _f.local_10, _f.local_14, 0x73, 1, 0, 0x200);
    if (FUN_0042ae40(page_subject, page_choice_2) != 0) {
        _f.local_10 += 0x22;
        LoadStringA(app_instance, 0x1fdc, (int)text_buffer, 0xff);
        _f.local_38 = (int)text_buffer;
        add_panel_control(1, _f.local_38, 0, _f.local_10, _f.local_14, 0x6e, 1, 0, 0x200);
    }
    if (page_choice_2 == 2 && find_driver(page_subject, page_choice_2) > 0) {
        _f.local_10 += 0x22;
        LoadStringA(app_instance, 0x1fdd, (int)text_buffer, 0xff);
        _f.local_3c = (int)text_buffer;
        add_panel_control(2, _f.local_3c, 0, _f.local_10, _f.local_14, 0x73, 2, 0, 0x200);
    }
    show_panel(0);
}
