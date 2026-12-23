// MATCH: exact
// Oracle function at virtual address 0x0046e0b0.

#include "text.h"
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
extern int lowest_rated_part();
extern int part_can_be_chosen();
extern int reload_part_pictures();
extern int money_text();
extern int newest_part();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void fit_cheapest_parts(int team, int seat, int first_component, int end_component)
{
    int the_cost;
    int local_8[19];
    int this_component;
    int the_work;
    int part_2;
    int local_1;
    int i;
    int amount_5;
    char this_text[200];

    amount_5 = 0;
    the_work = 0;
    for (this_component = first_component; this_component < end_component; this_component++) {
        if (part_can_be_chosen(team, seat, this_component) != 0) {
            the_cost = 0x7fffffff;
            part_2 = newest_part(team, this_component);
            for (i = 0; i <= part_2; i++) {
                if (parts[(this_component << 4) + i].cost <= the_cost) {
                    local_1 = ((unsigned char (*)[16])(&teams[team].part_owned[0][i]))[this_component][0];
                    the_cost = parts[(this_component << 4) + local_1].cost;
                    local_8[this_component] = local_1;
                }
            }
            amount_5 += parts[local_8[this_component] + (this_component << 4)].cost;
            the_work += 0xa;
        }
    }
    if (can_refit_car(team, the_work, amount_5) != 0) {
        sprintf((int)this_text, load_text(0x271a), money_text(amount_5));
        if (show_message(main_window, (int)this_text, load_title(0x26fa), 1) == 1) {
            for (this_component = first_component; this_component < end_component; this_component++) {
                if (part_can_be_chosen(team, seat, this_component) != 0 && fit_part(team, seat, this_component, local_8[this_component], 0) == 0 && take_spare_parts(team, ((unsigned char (*)[16])(&teams[team].part_owned[0][i]))[this_component][0]) != 0) {
                    fit_part(team, seat, this_component, ((unsigned char (*)[16])(&teams[team].part_owned[0][lowest_rated_part(team, this_component)]))[this_component][0], 0);
                }
            }
            send_fitted_parts(team, seat);
            close_panel(4);
            reload_part_pictures();
        }
    }
}
