// MATCH: exact
// Oracle function at virtual address 0x0046e4c0.

#include "part.h"
#include "team.h"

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

void FUN_0046e4c0(int team, int seat, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int title;
        int format;
        int component;
        int amount;
        int work;
        int part_owned;
        int i;
        char text[200];
        int score;
        int part;
        char local_4c[76];
    } _f;
#pragma pack(pop)

    _f.amount = 0;
    _f.work = 0;
    for (_f.component = param_3; ((&param_4)[0] + 0) > _f.component; _f.component++) {
        if (FUN_0046e8c0(team, seat, _f.component) != 0) {
            _f.score = 0x7fff;
            _f.part = newest_part(team, _f.component);
            for (_f.i = 0; (_f.part + 0) >= _f.i; _f.i++) {
                if (parts[(_f.component << 4) + _f.i].score <= _f.score) {
                    _f.part_owned = teams[(&team)[0]].part_owned[_f.component][_f.i];
                    _f.score = parts[(_f.component << 4) + _f.part_owned].score;
                    *(int *)(_f.local_4c + _f.component * 4) = _f.part_owned;
                }
            }
            _f.amount += parts[*(int *)(_f.local_4c + _f.component * 4) + (_f.component << 4)].cost;
            _f.work += 0xa;
        }
    }
    if (FUN_0046db80(team, _f.work, _f.amount) != 0) {
        LoadStringA(app_instance, 0x2718, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text, _f.format, money_text(_f.amount));
        LoadStringA(app_instance, 0x26fa, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        if (show_message(main_window, (int)_f.text, _f.title, 1) == 1) {
            for (_f.component = param_3; ((&param_4)[0] + 0) > _f.component; _f.component++) {
                if (FUN_0046e8c0(team, seat, _f.component) != 0 && FUN_0045bae0(team, seat, _f.component, *(int *)(_f.local_4c + _f.component * 4), 0) == 0 && FUN_0045c000(team, teams[(&team)[0]].part_owned[_f.component][_f.i]) != 0) {
                    FUN_0045bae0(team, seat, _f.component, ((unsigned char (*)[16])(&teams[team].part_owned[0][FUN_0046e810(team, _f.component)]))[_f.component][0], 0);
                }
            }
            FUN_0046daa0(team, seat);
            close_panel(4);
            FUN_0046ec20();
        }
    }
}
