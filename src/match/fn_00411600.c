// MATCH: exact
// Oracle function at virtual address 0x00411600.

extern int network_player;
extern int network_mode;
extern char unsaved_changes;
extern char text_buffer[];
extern char menus_are_on;
extern int main_window;
extern int app_instance;
extern char DAT_00715c14[];
extern int show_message();
extern int save_or_load();
extern int request_shared_save();
extern int open_notice();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void ask_to_save_or_load(int mode)
{
    char text[200];
    int the_text;
    int text_2;

    if (network_mode != 0) {
        if (network_player != 0) {
            LoadStringA(app_instance, 0x3b20, (int)text_buffer, 0xff);
            text_2 = (int)text_buffer;
            show_message(main_window, text_2, "Grand Prix Manager 2", 0);
            return;
            goto LAB_004116d0;
        }
        LoadStringA(app_instance, 0x3b22, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        strcpy((int)text, the_text);
        open_notice((int)text, 1, 0);
        request_shared_save(mode);
    }
    else {
    LAB_004116d0:
        ;
        menus_are_on = 0;
        if (save_or_load(mode, (int)DAT_00715c14) == 0) {
            unsaved_changes = 0;
        }
    }
}
