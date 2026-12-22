// MATCH: exact
// Oracle function at virtual address 0x00414a10.

extern char no_key_action[];
extern char driver_options_panel_action[];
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

void show_driver_options_panel(void)
{
    int this_label;
    int label;
    int string_id_5;
    int label_9;
    int the_string_id;
    int label_8;
    int string_id_3;
    int label_7;
    int the_label;
    int title_5;
    int the_tiles;
    int g;
    int the_height;
    int width_9;
    int local_8;

    the_tiles = 5;
    width_9 = 0xe1;
    local_8 = 0x1fd7;
    g = 0x25;
    the_height = 0xdc;
    if (page_choice_2 == 2) {
        the_height += 0x20;
    }
    if (contract_is_signed(page_subject, page_choice_2) != 0) {
        the_height += 0x20;
    }
    LoadStringA(app_instance, 0x79, (int)text_buffer, 0xff);
    title_5 = (int)text_buffer;
    open_panel(title_5, width_9, the_height, 0, (int)no_key_action, (int)driver_options_panel_action);
    LoadStringA(app_instance, 0x12f0, (int)text_buffer, 0xff);
    the_label = (int)text_buffer;
    add_panel_control(0, the_label, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    string_id_3 = local_8;
    local_8++;
    LoadStringA(app_instance, string_id_3, (int)text_buffer, 0xff);
    label_7 = (int)text_buffer;
    add_panel_control(0, label_7, 0, g, the_tiles, 0x65, 1, 0, 0x200);
    g += 0x22;
    the_string_id = local_8;
    local_8++;
    LoadStringA(app_instance, the_string_id, (int)text_buffer, 0xff);
    label_8 = (int)text_buffer;
    add_panel_control(0, label_8, 0, g, the_tiles, 0x6e, 1, 0, 0x200);
    g += 0x22;
    string_id_5 = local_8;
    local_8++;
    LoadStringA(app_instance, string_id_5, (int)text_buffer, 0xff);
    label_9 = (int)text_buffer;
    add_panel_control(0, label_9, 0, g, the_tiles, 0x73, 1, 0, 0x200);
    if (contract_is_signed(page_subject, page_choice_2) != 0) {
        g += 0x22;
        LoadStringA(app_instance, 0x1fdc, (int)text_buffer, 0xff);
        label = (int)text_buffer;
        add_panel_control(1, label, 0, g, the_tiles, 0x6e, 1, 0, 0x200);
    }
    if (page_choice_2 == 2 && find_driver(page_subject, page_choice_2) > 0) {
        g += 0x22;
        LoadStringA(app_instance, 0x1fdd, (int)text_buffer, 0xff);
        this_label = (int)text_buffer;
        add_panel_control(2, this_label, 0, g, the_tiles, 0x73, 2, 0, 0x200);
    }
    show_panel(0);
}
