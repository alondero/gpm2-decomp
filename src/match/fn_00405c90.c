// MATCH: exact
// Oracle function at virtual address 0x00405c90.

extern char text_buffer[];
extern int app_instance;
extern int add_panel_control();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void add_panel_buttons(int buttons)
{
#pragma pack(push, 1)
    struct {
        int label;
        int label_2;
        int label_3;
        int label_4;
        int label_5;
        int label_6;
        int label_7;
        int label_8;
    } _f;
#pragma pack(pop)

    if ((buttons & 1) != 0 || (buttons & 4) != 0) {
        LoadStringA(app_instance, 0x12f0, (int)text_buffer, 0xff);
        _f.label_8 = (int)text_buffer;
        add_panel_control(0, _f.label_8, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    }
    if ((buttons & 2) != 0) {
        LoadStringA(app_instance, 0x12f0, (int)text_buffer, 0xff);
        _f.label_7 = (int)text_buffer;
        add_panel_control(0, _f.label_7, 0, 0, 2, 0x6f, 1, 0, 0x4100);
        LoadStringA(app_instance, 0x12f1, (int)text_buffer, 0xff);
        _f.label_6 = (int)text_buffer;
        add_panel_control(0, _f.label_6, 0, 0, 2, 0x63, 1, 0, 0x5000);
    }
    else {
        if ((buttons & 4) != 0) {
            LoadStringA(app_instance, 0x12f2, (int)text_buffer, 0xff);
            _f.label_5 = (int)text_buffer;
            add_panel_control(0, _f.label_5, 0, 0, 2, 0x70, 1, 0, 0x5000);
            LoadStringA(app_instance, 0x12f3, (int)text_buffer, 0xff);
            _f.label_4 = (int)text_buffer;
            add_panel_control(0, _f.label_4, 0, 0, 2, 0x6e, 1, 0, 0x6000);
        }
        else {
            if ((buttons & 8) != 0) {
                LoadStringA(app_instance, 0x12f4, (int)text_buffer, 0xff);
                _f.label_3 = (int)text_buffer;
                add_panel_control(0, _f.label_3, 0, 0, 2, 0x79, 1, 0, 0x4100);
            }
            else {
                if ((buttons & 0x10) != 0) {
                    LoadStringA(app_instance, 0x12f4, (int)text_buffer, 0xff);
                    _f.label_2 = (int)text_buffer;
                    add_panel_control(0, _f.label_2, 0, 0, 2, 0x79, 1, 0, 0x5000);
                    LoadStringA(app_instance, 0x12f5, (int)text_buffer, 0xff);
                    _f.label = (int)text_buffer;
                    add_panel_control(0, _f.label, 0, 0, 2, 0x6e, 1, 0, 0x4100);
                }
            }
        }
    }
}
