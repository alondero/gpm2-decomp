// MATCH: exact
// Oracle function at virtual address 0x0046e4c0.

#include "part.h"
#include "team.h"

extern char DAT_0069f16c[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int close_panel();
extern int show_message();
extern int FUN_0045bae0();
extern int FUN_0045c000();
extern int FUN_0046daa0();
extern int FUN_0046db80();
extern int FUN_0046e810();
extern int FUN_0046e8c0();
extern int FUN_0046ec20();
extern int money_text();
extern int newest_part();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_0046e4c0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_138;
        int local_134;
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        int local_120;
        char local_11c[200];
        int local_54;
        int local_50;
        char local_4c[76];
    } _f;
#pragma pack(pop)

    _f.local_12c = 0;
    _f.local_128 = 0;
    for (_f.local_130 = param_3; ((&param_4)[0] + 0) > _f.local_130; _f.local_130++) {
        if (FUN_0046e8c0(param_1, param_2, _f.local_130) != 0) {
            _f.local_54 = 0x7fff;
            _f.local_50 = newest_part(param_1, _f.local_130);
            for (_f.local_120 = 0; (_f.local_50 + 0) >= _f.local_120; _f.local_120++) {
                if (parts[(_f.local_130 << 4) + _f.local_120].score <= _f.local_54) {
                    _f.local_124 = *(unsigned char *)(DAT_0069f16c + (_f.local_130 << 4) + ((&param_1)[0] + 0) * 0xe78 + _f.local_120);
                    _f.local_54 = parts[(_f.local_130 << 4) + _f.local_124].score;
                    *(int *)(_f.local_4c + _f.local_130 * 4) = _f.local_124;
                }
            }
            _f.local_12c += parts[*(int *)(_f.local_4c + _f.local_130 * 4) + (_f.local_130 << 4)].cost;
            _f.local_128 += 0xa;
        }
    }
    if (FUN_0046db80(param_1, _f.local_128, _f.local_12c) != 0) {
        LoadStringA(app_instance, 0x2718, (int)text_buffer, 0xff);
        _f.local_134 = (int)text_buffer;
        sprintf((int)_f.local_11c, _f.local_134, money_text(_f.local_12c));
        LoadStringA(app_instance, 0x26fa, (int)title_buffer, 0xff);
        _f.local_138 = (int)title_buffer;
        if (show_message(main_window, (int)_f.local_11c, _f.local_138, 1) == 1) {
            for (_f.local_130 = param_3; ((&param_4)[0] + 0) > _f.local_130; _f.local_130++) {
                if (FUN_0046e8c0(param_1, param_2, _f.local_130) != 0 && FUN_0045bae0(param_1, param_2, _f.local_130, *(int *)(_f.local_4c + _f.local_130 * 4), 0) == 0 && FUN_0045c000(param_1, *(unsigned char *)(DAT_0069f16c + (_f.local_130 << 4) + ((&param_1)[0] + 0) * 0xe78 + _f.local_120)) != 0) {
                    FUN_0045bae0(param_1, param_2, _f.local_130, ((unsigned char (*)[16])(&teams[param_1].part_owned[0][FUN_0046e810(param_1, _f.local_130)]))[_f.local_130][0], 0);
                }
            }
            FUN_0046daa0(param_1, param_2);
            close_panel(4);
            FUN_0046ec20();
        }
    }
}
