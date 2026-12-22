// MATCH: exact
// Oracle function at virtual address 0x004b20e0.

#include "chassis.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern int DAT_006abbc6;
extern int DAT_006abf7c;
extern int DAT_006abfe6;
extern int DAT_006ac066;
extern char DAT_006b4780[];
extern char DAT_006b603c[];
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int show_message();
extern int FUN_00459eb0();
extern int FUN_0046ee00();
extern int FUN_004b24d0();
extern int FUN_004c1760();
extern int FUN_004c17b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);

int FUN_004b20e0(int param_1)
{
#pragma pack(push, 1)
    struct {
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

    _f.local_10 = 0;
    _f.local_8 = 0;
    _f.local_18 = (int)(DAT_006b4780 + 0x17a0);
    _lread(param_1, _f.local_18, 0x90);
    *(struct chassis *)(DAT_006b603c + 4) = chassis[page_choice_1][page_choice_2];
    _f.local_c = (int)(DAT_006b4780 + 0x18c0);
    DAT_006abf7c = teams[page_choice_1].cash;
    DAT_006abfe6 = teams[page_choice_1].race_ledger[15];
    DAT_006ac066 = teams[page_choice_1].year_ledger[15];
    DAT_006abbc6 = teams[page_choice_1].mechanics.available;
    _f.local_4 = FUN_004b24d0(_f.local_18, _f.local_c);
    if (FUN_004c1760(page_choice_1, _f.local_4) == 0) {
        LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
        _f.local_1c = (int)title_buffer;
        LoadStringA(app_instance, 0x3b87, (int)text_buffer, 0xff);
        _f.local_20 = (int)text_buffer;
        show_message(main_window, _f.local_20, _f.local_1c, 0);
    }
    else {
        FUN_004c17b0(page_choice_1, _f.local_4);
        teams[page_choice_1].mechanics.available = DAT_006abbc6;
        teams[page_choice_1].cash = DAT_006abf7c;
        teams[page_choice_1].race_ledger[15] = DAT_006abfe6;
        teams[page_choice_1].year_ledger[15] = DAT_006ac066;
        *(short *)(_f.local_c + 0x2a) = *(short *)(_f.local_18 + 0x2a);
        *(short *)(_f.local_c + 0x16) = *(short *)(_f.local_18 + 0x16);
        *(short *)(_f.local_c + 0x18) = *(short *)(_f.local_18 + 0x18);
        *(short *)(_f.local_c + 0x1a) = *(short *)(_f.local_18 + 0x1a);
        *(short *)(_f.local_c + 0x2c) = *(short *)(_f.local_18 + 0x2c);
        for (_f.local_14 = 0; _f.local_14 < 7; _f.local_14++) {
            *(short *)(_f.local_c + _f.local_14 * 2 + 0x1c) = *(short *)(_f.local_18 + _f.local_14 * 2 + 0x1c);
        }
        for (_f.local_14 = 0; _f.local_14 < 4; _f.local_14++) {
            *(char *)(_f.local_14 + _f.local_c + 0x89) = *(char *)(_f.local_14 + _f.local_18 + 0x89);
        }
        *(short *)(_f.local_c + 0x72) = *(short *)(_f.local_18 + 0x72);
        *(short *)(_f.local_c + 0x76) = *(short *)(_f.local_18 + 0x76);
        *(short *)(_f.local_c + 0x74) = FUN_00459eb0(page_choice_1, page_choice_2);
        chassis[page_choice_1][page_choice_2] = *(struct chassis *)(DAT_006b603c + 4);
        chassis[page_choice_1][page_choice_2].weight = FUN_00459eb0(page_choice_1, page_choice_2);
        FUN_0046ee00(player_team, page_choice_2);
        LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
        _f.local_24 = (int)title_buffer;
        LoadStringA(app_instance, 0x3b96, (int)text_buffer, 0xff);
        _f.local_28 = (int)text_buffer;
        show_message(main_window, _f.local_28, _f.local_24, 0);
    }
    return 1;
}
