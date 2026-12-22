// MATCH: exact
// Oracle function at virtual address 0x0050a530.

extern int packet_count;
extern unsigned char text_buffer[];
extern int app_instance;
extern int main_window;
void close_chat_window();
void leave_network_game();
void close_notice();
void show_message();
void show_career_options_page();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void FUN_0050a530(char param_1)
{
    int the_first;
    int this_second;
    int the_third;
    int this_fallback;

    close_chat_window();
    packet_count = 0;
    leave_network_game();
    close_notice();
    switch (param_1) {
    case 2:
        LoadStringA(app_instance, 0x3b64, (char *)text_buffer, 0xff);
        this_second = (int)text_buffer;
        show_message(main_window, this_second, (int)"Grand Prix Manager 2", 0);
        break;
    case 1:
        LoadStringA(app_instance, 0x3b65, (char *)text_buffer, 0xff);
        the_first = (int)text_buffer;
        show_message(main_window, the_first, (int)"Grand Prix Manager 2", 0);
        break;
    case 3:
        LoadStringA(app_instance, 0x3b66, (char *)text_buffer, 0xff);
        the_third = (int)text_buffer;
        show_message(main_window, the_third, (int)"Grand Prix Manager 2", 0);
        break;
    default:
        LoadStringA(app_instance, 0x3b60, (char *)text_buffer, 0xff);
        this_fallback = (int)text_buffer;
        show_message(main_window, this_fallback, (int)"Grand Prix Manager 2", 0);
        break;
    }
    show_career_options_page();
}
