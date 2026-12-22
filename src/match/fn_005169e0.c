// MATCH: exact
// Oracle function at virtual address 0x005169e0.

extern int panel_y[];
extern char text_buffer[];
extern int panel_x[];
extern int panel_height;
extern int app_instance;
extern int panel_width;
void draw_panel_text();
void draw_bevel();
void fill_area();
int tyre_name_string();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_pit_job_menu_panel(void)
{
    int i;
    int text_3;

    i = 0;
    fill_area(panel_x[0], panel_y[0], panel_width, panel_height, 0x1e);
    draw_bevel(panel_x[0], panel_y[0], panel_width + panel_x[0], panel_height + panel_y[0], 0xa, 0xa, 0);
    for (; i < 4; i++) {
        LoadStringA(app_instance, tyre_name_string(i + 7), (int)text_buffer, 0xff);
        text_3 = (int)text_buffer;
        draw_panel_text(text_3, 8, i * 0x10 + 5, 0, 0xdc);
    }
}
