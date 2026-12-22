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
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0x55;
    _f.local_4 = 0x2207;
    draw_page_background(0x2c);
    _f.local_10 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.local_10, (int)text_buffer, 0xff);
    _f.local_c = (int)text_buffer;
    draw_panel_text(_f.local_c, 0x23, 0x3c, 4, 0xb);
    _f.local_18 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.local_18, (int)text_buffer, 0xff);
    _f.local_14 = (int)text_buffer;
    draw_panel_text(_f.local_14, 0x23, _f.local_8, 0, 0x64);
    _f.local_20 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.local_20, (int)text_buffer, 0xff);
    _f.local_1c = (int)text_buffer;
    draw_panel_text(_f.local_1c, 0x9b, _f.local_8, 0, 0x64);
    _f.local_28 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.local_28, (int)text_buffer, 0xff);
    _f.local_24 = (int)text_buffer;
    draw_panel_text(_f.local_24, 0xfa, _f.local_8, 0, 0x64);
    _f.local_30 = _f.local_4;
    _f.local_4++;
    LoadStringA(app_instance, _f.local_30, (int)text_buffer, 0xff);
    _f.local_2c = (int)text_buffer;
    draw_panel_text(_f.local_2c, 0x154, _f.local_8, 0, 0x64);
    FUN_0041ac80(0, 0);
}
