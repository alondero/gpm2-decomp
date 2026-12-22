// MATCH: exact
// Oracle function at virtual address 0x00518c80.

extern short page_context;
extern int page_choice_1;
extern int DAT_0069ec0e[];
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
void show_choose_circuit_page();
void show_message();
void play_music();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void open_choose_circuit_page()
{
    int the_title;
    int the_body;

    if (((unsigned char *)&DAT_0069ec0e[player_team * 926])[0] >= 2) {
        LoadStringA(app_instance, 0x1d9c, title_buffer, 0xff);
        the_title = (int)title_buffer;
        LoadStringA(app_instance, 0x1d9e, text_buffer, 0xff);
        the_body = (int)text_buffer;
        show_message(main_window, the_body, the_title, 0);
    } else {
        play_music(3, 0);
        page_context = 7;
        page_choice_1 = player_team;
        show_choose_circuit_page();
    }
}
