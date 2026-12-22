// MATCH: exact
// Oracle function at virtual address 0x00428040.

extern char DAT_004280b0[];
extern char DAT_00428180[];
extern char text_buffer[];
extern int app_instance;
extern int open_panel();
extern int add_panel_buttons();
extern int show_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00428040(void)
{
#pragma pack(push, 1)
    struct {
        int local_4;
    } _f;
#pragma pack(pop)

    return;
    LoadStringA(app_instance, 0x198d, (int)text_buffer, 0xff);
    _f.local_4 = (int)text_buffer;
    open_panel(_f.local_4, 0x1e0, 0x100, 0, (int)DAT_004280b0, (int)DAT_00428180);
    add_panel_buttons(0x10);
    show_panel(0);
}
