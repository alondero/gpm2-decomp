// MATCH: exact
// Oracle function at virtual address 0x0041ab00.

extern char text_buffer[];
extern int app_instance;
extern int draw_panel_text();
extern int draw_page_background();
extern int draw_injured_driver_rows();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_injured_drivers_page(void)
{
    int string_id_8;
    int text_5;
    int string_id_7;
    int text_4;
    int string_id;
    int text_3;
    int string_id_6;
    int the_text;
    int string_id_5;
    int text_2;
    int y;
    int local_1;

    y = 0x55;
    local_1 = 0x2207;
    draw_page_background(0x2c);
    string_id_5 = local_1;
    local_1++;
    LoadStringA(app_instance, string_id_5, (int)text_buffer, 0xff);
    text_2 = (int)text_buffer;
    draw_panel_text(text_2, 0x23, 0x3c, 4, 0xb);
    string_id_6 = local_1;
    local_1++;
    LoadStringA(app_instance, string_id_6, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_panel_text(the_text, 0x23, y, 0, 0x64);
    string_id = local_1;
    local_1++;
    LoadStringA(app_instance, string_id, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    draw_panel_text(text_3, 0x9b, y, 0, 0x64);
    string_id_7 = local_1;
    local_1++;
    LoadStringA(app_instance, string_id_7, (int)text_buffer, 0xff);
    text_4 = (int)text_buffer;
    draw_panel_text(text_4, 0xfa, y, 0, 0x64);
    string_id_8 = local_1;
    local_1++;
    LoadStringA(app_instance, string_id_8, (int)text_buffer, 0xff);
    text_5 = (int)text_buffer;
    draw_panel_text(text_5, 0x154, y, 0, 0x64);
    draw_injured_driver_rows(0, 0);
}
