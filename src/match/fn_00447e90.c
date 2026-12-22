// MATCH: exact
// Oracle function at virtual address 0x00447e90.

extern char DAT_00448020[];
extern char DAT_00448320[];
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
extern int FUN_00448530();
extern int FUN_004488d0();
extern int FUN_00449fb0();
extern int disable_control();
extern int FUN_0046f4f0();
extern int FUN_004ab610();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int FUN_00447e90(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        char local_14[20];
    } _f;
#pragma pack(pop)

    return 0;
    FUN_004488d0();
    if (FUN_004ab610() == 1) {
        FUN_00448530();
        return 0;
    }
    LoadStringA(app_instance, 0x127a, (int)text_buffer, 0xff);
    _f.local_18 = (int)text_buffer;
    open_panel(_f.local_18, 0x1a4, 0xa8, 0, (int)DAT_00448020, (int)DAT_00448320);
    panel_flags |= 0x20;
    FUN_00449fb0(1);
    add_panel_hotspot(0, 0x14, 0x46, 0x78, 0x14);
    add_panel_hotspot(0, 0x14, 0x5f, 0x78, 0x14);
    sprintf((int)_f.local_14, (int)DAT_00717338, DAT_00716258);
    FUN_0046f4f0(0x8c, 0x46, 0xb4, 0x58, 0, 2, (int)_f.local_14, 0);
    add_panel_hotspot(0, 0xe6, 0x46, 0x78, 0x14);
    add_panel_hotspot(0, 0xe6, 0x5f, 0x78, 0x14);
    sprintf((int)_f.local_14, (int)DAT_0071733c, DAT_0071625a);
    FUN_0046f4f0(0x159, 0x46, 0x181, 0x58, 0, 2, (int)_f.local_14, 0);
    if (DAT_00716258 == 0) {
        disable_control(3);
    }
    if (DAT_0071625a == 0) {
        disable_control(6);
    }
    show_panel(0);
    return 1;
}
