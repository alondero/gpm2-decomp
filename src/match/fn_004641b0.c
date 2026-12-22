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

void stop_making_part(int team, int component)
{
    int title_2;
    int text;
    int this_title;
    int the_text;

    if (component >= 0x13) {
        if (*(short *)(DAT_0069ee7a + team * 0xe78 + component * 2) != 0 || *(short *)(DAT_0069ee92 + team * 0xe78 + component * 2) != 0 || teams[team].line_share[0].line[component + 5] != 0) {
            *(short *)(DAT_0069ee7a + team * 0xe78 + component * 2) = 0;
            *(short *)(DAT_0069ee92 + team * 0xe78 + component * 2) = 0;
            teams[team].line_share[0].line[component + 5] = 0;
            *(int *)(DAT_0069f05a + team * 0xe78 + (component - 0x13) * 0xc) = 0;
            *(int *)(DAT_0069f05e + team * 0xe78 + (component - 0x13) * 0xc) = 0;
            *(int *)(DAT_0069f062 + team * 0xe78 + (component - 0x13) * 0xc) = 0;
            LoadStringA(app_instance, 0x12d, (int)title_buffer, 0xff);
            title_2 = (int)title_buffer;
            LoadStringA(app_instance, 0x2412, (int)text_buffer, 0xff);
            text = (int)text_buffer;
            show_message(main_window, text, title_2, 0);
        }
    }
    else {
        if (teams[team].part_allocation[component] != 0) {
            teams[team].part_stage[component] = 0;
            *(short *)(DAT_0069eb80 + component * 2 + (team + 0) * 0xe78) = 0;
            teams[team].part_allocation[component] = 0;
            LoadStringA(app_instance, 0x12d, (int)title_buffer, 0xff);
            this_title = (int)title_buffer;
            LoadStringA(app_instance, 0x2412, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            show_message(main_window, the_text, this_title, 0);
        }
    }
}
