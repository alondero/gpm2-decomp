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
extern int FUN_0044d760();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_004641b0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (param_2 >= 0x13) {
        if (*(short *)(DAT_0069ee7a + param_1 * 0xe78 + param_2 * 2) != 0 || *(short *)(DAT_0069ee92 + param_1 * 0xe78 + param_2 * 2) != 0 || teams[param_1].line_share[0].line[param_2 + 5] != 0) {
            *(short *)(DAT_0069ee7a + param_1 * 0xe78 + param_2 * 2) = 0;
            *(short *)(DAT_0069ee92 + param_1 * 0xe78 + param_2 * 2) = 0;
            teams[param_1].line_share[0].line[param_2 + 5] = 0;
            *(int *)(DAT_0069f05a + param_1 * 0xe78 + (param_2 - 0x13) * 0xc) = 0;
            *(int *)(DAT_0069f05e + param_1 * 0xe78 + (param_2 - 0x13) * 0xc) = 0;
            *(int *)(DAT_0069f062 + param_1 * 0xe78 + (param_2 - 0x13) * 0xc) = 0;
            LoadStringA(app_instance, 0x12d, (int)title_buffer, 0xff);
            _f.local_4 = (int)title_buffer;
            LoadStringA(app_instance, 0x2412, (int)text_buffer, 0xff);
            _f.local_8 = (int)text_buffer;
            FUN_0044d760(main_window, _f.local_8, _f.local_4, 0);
        }
    }
    else {
        if (teams[param_1].part_allocation[param_2] != 0) {
            teams[param_1].part_stage[param_2] = 0;
            *(short *)(DAT_0069eb80 + param_2 * 2 + (param_1 + 0) * 0xe78) = 0;
            teams[param_1].part_allocation[param_2] = 0;
            LoadStringA(app_instance, 0x12d, (int)title_buffer, 0xff);
            _f.local_c = (int)title_buffer;
            LoadStringA(app_instance, 0x2412, (int)text_buffer, 0xff);
            _f.local_10 = (int)text_buffer;
            FUN_0044d760(main_window, _f.local_10, _f.local_c, 0);
        }
    }
}
