// MATCH: exact
// Oracle function at virtual address 0x00405c90.

extern char text_buffer[];
extern int app_instance;
extern int add_panel_control();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void add_panel_buttons(int param_1)
{
#pragma pack(push, 1)
    struct {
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

    if ((param_1 & 1) != 0 || (param_1 & 4) != 0) {
        LoadStringA(app_instance, 0x12f0, (int)text_buffer, 0xff);
        _f.local_4 = (int)text_buffer;
        add_panel_control(0, _f.local_4, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    }
    if ((param_1 & 2) != 0) {
        LoadStringA(app_instance, 0x12f0, (int)text_buffer, 0xff);
        _f.local_8 = (int)text_buffer;
        add_panel_control(0, _f.local_8, 0, 0, 2, 0x6f, 1, 0, 0x4100);
        LoadStringA(app_instance, 0x12f1, (int)text_buffer, 0xff);
        _f.local_c = (int)text_buffer;
        add_panel_control(0, _f.local_c, 0, 0, 2, 0x63, 1, 0, 0x5000);
    }
    else {
        if ((param_1 & 4) != 0) {
            LoadStringA(app_instance, 0x12f2, (int)text_buffer, 0xff);
            _f.local_10 = (int)text_buffer;
            add_panel_control(0, _f.local_10, 0, 0, 2, 0x70, 1, 0, 0x5000);
            LoadStringA(app_instance, 0x12f3, (int)text_buffer, 0xff);
            _f.local_14 = (int)text_buffer;
            add_panel_control(0, _f.local_14, 0, 0, 2, 0x6e, 1, 0, 0x6000);
        }
        else {
            if ((param_1 & 8) != 0) {
                LoadStringA(app_instance, 0x12f4, (int)text_buffer, 0xff);
                _f.local_18 = (int)text_buffer;
                add_panel_control(0, _f.local_18, 0, 0, 2, 0x79, 1, 0, 0x4100);
            }
            else {
                if ((param_1 & 0x10) != 0) {
                    LoadStringA(app_instance, 0x12f4, (int)text_buffer, 0xff);
                    _f.local_1c = (int)text_buffer;
                    add_panel_control(0, _f.local_1c, 0, 0, 2, 0x79, 1, 0, 0x5000);
                    LoadStringA(app_instance, 0x12f5, (int)text_buffer, 0xff);
                    _f.local_20 = (int)text_buffer;
                    add_panel_control(0, _f.local_20, 0, 0, 2, 0x6e, 1, 0, 0x4100);
                }
            }
        }
    }
}
