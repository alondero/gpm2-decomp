// MATCH: exact
// Oracle function at virtual address 0x0041ab00.

extern char text_buffer[];
extern int app_instance;
extern int draw_panel_text();
extern int draw_page_background();
extern int FUN_0041ac80();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_injured_drivers_page(void)
{
#pragma pack(push, 1)
    struct {
        int string_id;
        int text;
        int string_id_2;
        int text_2;
        int string_id_3;
        int text_3;
        int string_id_4;
        int text_4;
        int string_id_5;
        int text_5;
        int y;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.y = 0x55;
    _f.local_4 = 0x2207;
    draw_page_background(0x2c);
    _f.string_id_5 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.string_id_5, (int)text_buffer, 0xff);
    _f.text_5 = (int)text_buffer;
    draw_panel_text(_f.text_5, 0x23, 0x3c, 4, 0xb);
    _f.string_id_4 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.string_id_4, (int)text_buffer, 0xff);
    _f.text_4 = (int)text_buffer;
    draw_panel_text(_f.text_4, 0x23, _f.y, 0, 0x64);
    _f.string_id_3 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.string_id_3, (int)text_buffer, 0xff);
    _f.text_3 = (int)text_buffer;
    draw_panel_text(_f.text_3, 0x9b, _f.y, 0, 0x64);
    _f.string_id_2 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.string_id_2, (int)text_buffer, 0xff);
    _f.text_2 = (int)text_buffer;
    draw_panel_text(_f.text_2, 0xfa, _f.y, 0, 0x64);
    _f.string_id = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.string_id, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    draw_panel_text(_f.text, 0x154, _f.y, 0, 0x64);
    FUN_0041ac80(0, 0);
}
