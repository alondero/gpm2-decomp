// MATCH: exact
// Oracle function at virtual address 0x004641b0.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern char DAT_0069eb80[];
extern char DAT_0069ee7a[];
extern char DAT_0069ee92[];
extern char DAT_0069f05a[];
extern char DAT_0069f05e[];
extern char DAT_0069f062[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_004641b0(int team, int param_2)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int text_2;
        int title_2;
    } _f;
#pragma pack(pop)

    if (param_2 >= 0x13) {
        if (*(short *)(DAT_0069ee7a + team * 0xe78 + param_2 * 2) != 0 || *(short *)(DAT_0069ee92 + team * 0xe78 + param_2 * 2) != 0 || teams[team].line_share[0].line[param_2 + 5] != 0) {
            *(short *)(DAT_0069ee7a + team * 0xe78 + param_2 * 2) = 0;
            *(short *)(DAT_0069ee92 + team * 0xe78 + param_2 * 2) = 0;
            teams[team].line_share[0].line[param_2 + 5] = 0;
            *(int *)(DAT_0069f05a + team * 0xe78 + (param_2 - 0x13) * 0xc) = 0;
            *(int *)(DAT_0069f05e + team * 0xe78 + (param_2 - 0x13) * 0xc) = 0;
            *(int *)(DAT_0069f062 + team * 0xe78 + (param_2 - 0x13) * 0xc) = 0;
            LoadStringA(app_instance, 0x12d, (int)title_buffer, 0xff);
            _f.title_2 = (int)title_buffer;
            LoadStringA(app_instance, 0x2412, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            show_message(main_window, _f.text_2, _f.title_2, 0);
        }
    }
    else {
        if (teams[team].part_allocation[param_2] != 0) {
            teams[team].part_stage[param_2] = 0;
            *(short *)(DAT_0069eb80 + param_2 * 2 + (team + 0) * 0xe78) = 0;
            teams[team].part_allocation[param_2] = 0;
            LoadStringA(app_instance, 0x12d, (int)title_buffer, 0xff);
            _f.title = (int)title_buffer;
            LoadStringA(app_instance, 0x2412, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            show_message(main_window, _f.text, _f.title, 0);
        }
    }
}
