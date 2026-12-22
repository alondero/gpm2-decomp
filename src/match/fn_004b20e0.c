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
extern int chassis_parts_score();
extern int FUN_0046ee00();
extern int FUN_004b24d0();
extern int mechanics_have_work();
extern int take_mechanics_work();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);

int FUN_004b20e0(int file)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int text_2;
        int title_2;
        int buffer;
        int i;
        int local_10;
        int part;
        int local_8;
        int work;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0;
    _f.local_8 = 0;
    _f.buffer = (int)(DAT_006b4780 + 0x17a0);
    _lread(file, _f.buffer, 0x90);
    *(struct chassis *)(DAT_006b603c + 4) = chassis[page_choice_1][page_choice_2];
    _f.part = (int)(DAT_006b4780 + 0x18c0);
    DAT_006abf7c = teams[page_choice_1].cash;
    DAT_006abfe6 = teams[page_choice_1].race_ledger[15];
    DAT_006ac066 = teams[page_choice_1].year_ledger[15];
    DAT_006abbc6 = teams[page_choice_1].mechanics.available;
    _f.work = FUN_004b24d0(_f.buffer, _f.part);
    if (mechanics_have_work(page_choice_1, _f.work) == 0) {
        LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
        _f.title_2 = (int)title_buffer;
        LoadStringA(app_instance, 0x3b87, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        show_message(main_window, _f.text_2, _f.title_2, 0);
    }
    else {
        take_mechanics_work(page_choice_1, _f.work);
        teams[page_choice_1].mechanics.available = DAT_006abbc6;
        teams[page_choice_1].cash = DAT_006abf7c;
        teams[page_choice_1].race_ledger[15] = DAT_006abfe6;
        teams[page_choice_1].year_ledger[15] = DAT_006ac066;
        *(short *)(_f.part + 0x2a) = *(short *)(_f.buffer + 0x2a);
        *(short *)(_f.part + 0x16) = *(short *)(_f.buffer + 0x16);
        *(short *)(_f.part + 0x18) = *(short *)(_f.buffer + 0x18);
        *(short *)(_f.part + 0x1a) = *(short *)(_f.buffer + 0x1a);
        *(short *)(_f.part + 0x2c) = *(short *)(_f.buffer + 0x2c);
        for (_f.i = 0; _f.i < 7; _f.i++) {
            *(short *)(_f.part + _f.i * 2 + 0x1c) = *(short *)(_f.buffer + _f.i * 2 + 0x1c);
        }
        for (_f.i = 0; _f.i < 4; _f.i++) {
            *(char *)(_f.i + _f.part + 0x89) = *(char *)(_f.i + _f.buffer + 0x89);
        }
        *(short *)(_f.part + 0x72) = *(short *)(_f.buffer + 0x72);
        *(short *)(_f.part + 0x76) = *(short *)(_f.buffer + 0x76);
        *(short *)(_f.part + 0x74) = chassis_parts_score(page_choice_1, page_choice_2);
        chassis[page_choice_1][page_choice_2] = *(struct chassis *)(DAT_006b603c + 4);
        chassis[page_choice_1][page_choice_2].weight = chassis_parts_score(page_choice_1, page_choice_2);
        FUN_0046ee00(player_team, page_choice_2);
        LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x3b96, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        show_message(main_window, _f.text, _f.title, 0);
    }
    return 1;
}
