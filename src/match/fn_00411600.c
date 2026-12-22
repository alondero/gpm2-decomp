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

void FUN_00411600(int mode)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        char text_3[200];
    } _f;
#pragma pack(pop)

    if (network_mode != 0) {
        if (network_player != 0) {
            LoadStringA(app_instance, 0x3b20, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            show_message(main_window, _f.text_2, "Grand Prix Manager 2", 0);
            return;
            goto LAB_004116d0;
        }
        LoadStringA(app_instance, 0x3b22, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        strcpy((int)_f.text_3, _f.text);
        open_notice((int)_f.text_3, 1, 0);
        FUN_005040a0(mode);
    }
    else {
    LAB_004116d0:
        ;
        DAT_006dc700 = 0;
        if (save_or_load(mode, (int)DAT_00715c14) == 0) {
            unsaved_changes = 0;
        }
    }
}
