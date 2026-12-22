// MATCH: exact
// Oracle function at virtual address 0x00410f70.

extern int DAT_005b022c;
extern int DAT_005b0234;
extern char DAT_005b0240[];
extern char DAT_005b0310[];
extern int panel_y;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_centred_text();
extern int show_panel();
extern int refresh_panel();
extern int FUN_004110d0();
extern int palette_is_black();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00410f70(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int string_id;
        int y;
        int text;
    } _f;
#pragma pack(pop)

    _f.string_id = 0x1388;
    if ((param_1 & 4) != 0) {
    }
    else {
        show_panel(4);
    }
    _f.string_id += *(int *)(DAT_005b0310 + DAT_005b022c * 4);
    _f.y = panel_y + 0x28;
    _f.y += (0xc - *(int *)(DAT_005b0240 + DAT_005b022c * 4)) / 2 << 4;
    _f.local_10 = 0;
    for (; *(int *)(DAT_005b0240 + DAT_005b022c * 4) > _f.local_10; _f.local_10++, _f.string_id++) {
        LoadStringA(app_instance, _f.string_id, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        if (*(char *)(_f.text) == 0x2a) {
            if (palette_is_black() != 0) {
                text_colour = 0x8e;
            }
            else {
                text_colour = 0x64;
            }
            _f.text++;
        }
        else {
            text_colour = 0xdc;
        }
        FUN_004110d0(_f.text);
        draw_centred_text(_f.text, 0x140, _f.y, 0);
        _f.y += 0x10;
    }
    _f.local_14 = DAT_005b022c;
    DAT_005b022c++;
    if (((&DAT_005b0234)[0] + 0) < _f.local_14) {
        DAT_005b022c = 0;
    }
    if ((param_1 & 4) != 0) {
    }
    else {
        refresh_panel();
    }
}
