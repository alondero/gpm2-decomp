// MATCH: exact
// Oracle function at virtual address 0x0046e920.

#include "rules.h"
#include "part.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int close_panel();
extern int show_message();
extern int fit_part();
extern int take_spare_parts();
extern int send_fitted_parts();
extern int can_refit_car();
extern int part_can_be_chosen();
extern int reload_part_pictures();
extern int money_text();
extern int newest_part();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void fit_best_parts(int team, int seat, int first_component, int end_component)
{
    int title;
    int format;
    int amount;
    int the_component;
    int work_3;
    int the_part;
    char text_9[200];

    amount = 0;
    work_3 = 0;
    for (the_component = first_component; the_component < end_component; the_component++) {
        if (part_can_be_chosen(team, seat, the_component) != 0) {
            the_part = newest_part(team, the_component);
            amount += parts[teams[team].part_owned[the_component][the_part] + (the_component << 4)].cost;
            work_3 += 0xa;
        }
    }
    if (can_refit_car(team, work_3, amount) != 0) {
        LoadStringA(app_instance, 0x2719, (int)text_buffer, 0xff);
        format = (int)text_buffer;
        sprintf((int)text_9, format, money_text(amount));
        LoadStringA(app_instance, 0x26fa, (int)title_buffer, 0xff);
        title = (int)title_buffer;
        if (show_message(main_window, (int)text_9, title, 1) == 1) {
            for (the_component = first_component; the_component < end_component; the_component++) {
                if (part_can_be_chosen(team, seat, the_component) != 0) {
                    the_part = newest_part(team, the_component);
                    if (fit_part(team, seat, the_component, ((unsigned char (*)[16])(&teams[team].part_owned[0][the_part]))[the_component][0], 0) == 0 && take_spare_parts(team, ((unsigned char (*)[16])(&teams[team].part_owned[0][the_part]))[the_component][0]) != 0) {
                        fit_part(team, seat, the_component, teams[team].part_owned[the_component][rules.newest_legal_part[the_component]], 0);
                    }
                }
            }
            send_fitted_parts(team, seat);
            close_panel(4);
            reload_part_pictures();
        }
    }
}
