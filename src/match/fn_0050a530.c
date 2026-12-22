// MATCH: exact
// Oracle function at virtual address 0x0050a530.

extern int DAT_0057b294;
extern unsigned char text_buffer[];
extern int app_instance;
extern int main_window;
void FUN_005066c0();
void FUN_00504cf0();
void close_notice();
void show_message();
void show_career_options_page();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void FUN_0050a530(char param_1)
{
    struct frame {
        int fallback;
        int third;
        int first;
        int second;
    } f;

    FUN_005066c0();
    DAT_0057b294 = 0;
    FUN_00504cf0();
    close_notice();
    switch (param_1) {
    case 2:
        LoadStringA(app_instance, 0x3b64, (char *)text_buffer, 0xff);
        f.second = (int)text_buffer;
        show_message(main_window, f.second, (int)"Grand Prix Manager 2", 0);
        break;
    case 1:
        LoadStringA(app_instance, 0x3b65, (char *)text_buffer, 0xff);
        f.first = (int)text_buffer;
        show_message(main_window, f.first, (int)"Grand Prix Manager 2", 0);
        break;
    case 3:
        LoadStringA(app_instance, 0x3b66, (char *)text_buffer, 0xff);
        f.third = (int)text_buffer;
        show_message(main_window, f.third, (int)"Grand Prix Manager 2", 0);
        break;
    default:
        LoadStringA(app_instance, 0x3b60, (char *)text_buffer, 0xff);
        f.fallback = (int)text_buffer;
        show_message(main_window, f.fallback, (int)"Grand Prix Manager 2", 0);
        break;
    }
    show_career_options_page();
}
