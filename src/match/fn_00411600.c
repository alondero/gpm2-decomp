// MATCH: exact
// Oracle function at virtual address 0x00411600.

extern int network_player;
extern int network_mode;
extern char unsaved_changes;
extern char text_buffer[];
extern char DAT_006dc700;
extern int main_window;
extern int app_instance;
extern char DAT_00715c14[];
extern int show_message();
extern int save_or_load();
extern int FUN_005040a0();
extern int open_notice();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void FUN_00411600(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    if (network_mode != 0) {
        if (network_player != 0) {
            LoadStringA(app_instance, 0x3b20, (int)text_buffer, 0xff);
            _f.local_cc = (int)text_buffer;
            show_message(main_window, _f.local_cc, "Grand Prix Manager 2", 0);
            return;
            goto LAB_004116d0;
        }
        LoadStringA(app_instance, 0x3b22, (int)text_buffer, 0xff);
        _f.local_d0 = (int)text_buffer;
        strcpy((int)_f.local_c8, _f.local_d0);
        open_notice((int)_f.local_c8, 1, 0);
        FUN_005040a0(param_1);
    }
    else {
    LAB_004116d0:
        ;
        DAT_006dc700 = 0;
        if (save_or_load(param_1, (int)DAT_00715c14) == 0) {
            unsaved_changes = 0;
        }
    }
}
