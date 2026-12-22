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
extern int contract_is_signed();
extern int find_driver();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00414a10(void)
{
#pragma pack(push, 1)
    struct {
        int label;
        int label_2;
        int string_id;
        int label_3;
        int string_id_2;
        int label_4;
        int string_id_3;
        int label_5;
        int label_6;
        int title;
        int tiles;
        int y;
        int height;
        int width;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.tiles = 5;
    _f.width = 0xe1;
    _f.local_4 = 0x1fd7;
    _f.y = 0x25;
    _f.height = 0xdc;
    if (page_choice_2 == 2) {
        _f.height += 0x20;
    }
    if (contract_is_signed(page_subject, page_choice_2) != 0) {
        _f.height += 0x20;
    }
    LoadStringA(app_instance, 0x79, (int)text_buffer, 0xff);
    _f.title = (int)text_buffer;
    open_panel(_f.title, _f.width, _f.height, 0, (int)no_key_action, (int)DAT_00414cd0);
    LoadStringA(app_instance, 0x12f0, (int)text_buffer, 0xff);
    _f.label_6 = (int)text_buffer;
    add_panel_control(0, _f.label_6, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    _f.string_id_3 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.string_id_3, (int)text_buffer, 0xff);
    _f.label_5 = (int)text_buffer;
    add_panel_control(0, _f.label_5, 0, _f.y, _f.tiles, 0x65, 1, 0, 0x200);
    _f.y += 0x22;
    _f.string_id_2 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.string_id_2, (int)text_buffer, 0xff);
    _f.label_4 = (int)text_buffer;
    add_panel_control(0, _f.label_4, 0, _f.y, _f.tiles, 0x6e, 1, 0, 0x200);
    _f.y += 0x22;
    _f.string_id = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.string_id, (int)text_buffer, 0xff);
    _f.label_3 = (int)text_buffer;
    add_panel_control(0, _f.label_3, 0, _f.y, _f.tiles, 0x73, 1, 0, 0x200);
    if (contract_is_signed(page_subject, page_choice_2) != 0) {
        _f.y += 0x22;
        LoadStringA(app_instance, 0x1fdc, (int)text_buffer, 0xff);
        _f.label_2 = (int)text_buffer;
        add_panel_control(1, _f.label_2, 0, _f.y, _f.tiles, 0x6e, 1, 0, 0x200);
    }
    if (page_choice_2 == 2 && find_driver(page_subject, page_choice_2) > 0) {
        _f.y += 0x22;
        LoadStringA(app_instance, 0x1fdd, (int)text_buffer, 0xff);
        _f.label = (int)text_buffer;
        add_panel_control(2, _f.label, 0, _f.y, _f.tiles, 0x73, 2, 0, 0x200);
    }
    show_panel(0);
}
