// MATCH: exact
// Oracle function at virtual address 0x00428040.

extern char draw_salary_panel[];
extern char salary_panel_action[];
extern char text_buffer[];
extern int app_instance;
extern int open_panel();
extern int add_panel_buttons();
extern int show_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_salary_panel(void)
{
    int the_title;

    return;
    LoadStringA(app_instance, 0x198d, (int)text_buffer, 0xff);
    the_title = (int)text_buffer;
    open_panel(the_title, 0x1e0, 0x100, 0, (int)draw_salary_panel, (int)salary_panel_action);
    add_panel_buttons(0x10);
    show_panel(0);
}
