// MATCH: exact
// Oracle function at virtual address 0x00447e90.

extern char draw_time_control_panel[];
extern char time_control_panel_action[];
extern char text_buffer[];
extern int app_instance;
extern int panel_flags;
extern char DAT_00716258;
extern char DAT_0071625a;
extern char DAT_00717338[];
extern char DAT_0071733c[];
extern int open_panel();
extern int add_panel_hotspot();
extern int show_panel();
extern int start_time_limit();
extern int stop_time_limit();
extern int add_customise_buttons();
extern int disable_control();
extern int add_panel_text_field();
extern int FUN_004ab610();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int show_time_control_panel(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        char local_14[20];
    } _f;
#pragma pack(pop)

    return 0;
    stop_time_limit();
    if (FUN_004ab610() == 1) {
        start_time_limit();
        return 0;
    }
    LoadStringA(app_instance, 0x127a, (int)text_buffer, 0xff);
    _f.local_18 = (int)text_buffer;
    open_panel(_f.local_18, 0x1a4, 0xa8, 0, (int)draw_time_control_panel, (int)time_control_panel_action);
    panel_flags |= 0x20;
    add_customise_buttons(1);
    add_panel_hotspot(0, 0x14, 0x46, 0x78, 0x14);
    add_panel_hotspot(0, 0x14, 0x5f, 0x78, 0x14);
    sprintf((int)_f.local_14, (int)DAT_00717338, DAT_00716258);
    add_panel_text_field(0x8c, 0x46, 0xb4, 0x58, 0, 2, (int)_f.local_14, 0);
    add_panel_hotspot(0, 0xe6, 0x46, 0x78, 0x14);
    add_panel_hotspot(0, 0xe6, 0x5f, 0x78, 0x14);
    sprintf((int)_f.local_14, (int)DAT_0071733c, DAT_0071625a);
    add_panel_text_field(0x159, 0x46, 0x181, 0x58, 0, 2, (int)_f.local_14, 0);
    if (DAT_00716258 == 0) {
        disable_control(3);
    }
    if (DAT_0071625a == 0) {
        disable_control(6);
    }
    show_panel(0);
    return 1;
}
