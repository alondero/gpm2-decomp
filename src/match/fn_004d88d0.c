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

void FUN_004d88d0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        char local_64[100];
    } _f;
#pragma pack(pop)

    _f.local_68 = 0x91;
    LoadStringA(app_instance, 0xa0a, (int)text_buffer, 0xff);
    _f.local_6c = (int)text_buffer;
    draw_text(_f.local_6c, 0x78, 0x64, 0);
    _f.local_68 += 0x14;
    LoadStringA(app_instance, 0xa0b, (int)text_buffer, 0xff);
    _f.local_70 = (int)text_buffer;
    draw_text(_f.local_70, 0x78, _f.local_68, 0);
    _f.local_68 += 0x14;
    LoadStringA(app_instance, 0xa0c, (int)text_buffer, 0xff);
    _f.local_74 = (int)text_buffer;
    draw_text(_f.local_74, 0x78, _f.local_68, 0);
    LoadStringA(app_instance, 0xa0d, (int)text_buffer, 0xff);
    _f.local_78 = (int)text_buffer;
    sprintf((int)_f.local_64, _f.local_78, *(int *)(DAT_005beb92 + param_1 * 0xb7c + page_choice_3 * 0x2a), *(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a), *(int *)(DAT_005beb9a + param_1 * 0xb7c + page_choice_3 * 0x2a), *(int *)(DAT_005beb9e + param_1 * 0xb7c + page_choice_3 * 0x2a), *(int *)(DAT_005beba2 + param_1 * 0xb7c + page_choice_3 * 0x2a));
    _f.local_68 += 0x14;
    draw_text((int)_f.local_64, 0x78, _f.local_68, 0);
}
