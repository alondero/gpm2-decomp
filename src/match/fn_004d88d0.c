// MATCH: exact
// Oracle function at virtual address 0x004d88d0.

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beb9e[];
extern char DAT_005beba2[];
extern int page_choice_3;
extern char text_buffer[];
extern int app_instance;
extern int draw_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004d88d0(int team)
{
#pragma pack(push, 1)
    struct {
        int format;
        int text;
        int text_2;
        int text_3;
        int y;
        char text_4[100];
    } _f;
#pragma pack(pop)

    _f.y = 0x91;
    LoadStringA(app_instance, 0xa0a, (int)text_buffer, 0xff);
    _f.text_3 = (int)text_buffer;
    draw_text(_f.text_3, 0x78, 0x64, 0);
    _f.y += 0x14;
    LoadStringA(app_instance, 0xa0b, (int)text_buffer, 0xff);
    _f.text_2 = (int)text_buffer;
    draw_text(_f.text_2, 0x78, _f.y, 0);
    _f.y += 0x14;
    LoadStringA(app_instance, 0xa0c, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    draw_text(_f.text, 0x78, _f.y, 0);
    LoadStringA(app_instance, 0xa0d, (int)text_buffer, 0xff);
    _f.format = (int)text_buffer;
    sprintf((int)_f.text_4, _f.format, *(int *)(DAT_005beb92 + team * 0xb7c + page_choice_3 * 0x2a), *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a), *(int *)(DAT_005beb9a + team * 0xb7c + page_choice_3 * 0x2a), *(int *)(DAT_005beb9e + team * 0xb7c + page_choice_3 * 0x2a), *(int *)(DAT_005beba2 + team * 0xb7c + page_choice_3 * 0x2a));
    _f.y += 0x14;
    draw_text((int)_f.text_4, 0x78, _f.y, 0);
}
