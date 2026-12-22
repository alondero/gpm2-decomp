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

void fit_lowest_rated_parts(int team, int seat, int first_component, int end_component)
{
    char this_text[200];
    int amount_4;
    int the_work;
    int title_m;
    int score_8;
    int part_owned_2;
    int the_part;
    int this_component;
    int format_2;
    char local_8[76];
    int i;

    amount_4 = 0;
    the_work = 0;
    for (this_component = first_component; ((&end_component)[0] + 0) > this_component; this_component++) {
        if (part_can_be_chosen(team, seat, this_component) != 0) {
            score_8 = 0x7fff;
            the_part = newest_part(team, this_component);
            for (i = 0; (the_part + 0) >= i; i++) {
                if (parts[(this_component << 4) + i].score <= score_8) {
                    part_owned_2 = teams[(&team)[0]].part_owned[this_component][i];
                    score_8 = parts[(this_component << 4) + part_owned_2].score;
                    *(int *)(local_8 + this_component * 4) = part_owned_2;
                }
            }
            amount_4 += parts[*(int *)(local_8 + this_component * 4) + (this_component << 4)].cost;
            the_work += 0xa;
        }
    }
    if (can_refit_car(team, the_work, amount_4) != 0) {
        LoadStringA(app_instance, 0x2718, (int)text_buffer, 0xff);
        format_2 = (int)text_buffer;
        sprintf((int)this_text, format_2, money_text(amount_4));
        LoadStringA(app_instance, 0x26fa, (int)title_buffer, 0xff);
        title_m = (int)title_buffer;
        if (show_message(main_window, (int)this_text, title_m, 1) == 1) {
            for (this_component = first_component; ((&end_component)[0] + 0) > this_component; this_component++) {
                if (part_can_be_chosen(team, seat, this_component) != 0 && fit_part(team, seat, this_component, *(int *)(local_8 + this_component * 4), 0) == 0 && take_spare_parts(team, teams[(&team)[0]].part_owned[this_component][i]) != 0) {
                    fit_part(team, seat, this_component, ((unsigned char (*)[16])(&teams[team].part_owned[0][lowest_rated_part(team, this_component)]))[this_component][0], 0);
                }
            }
            send_fitted_parts(team, seat);
            close_panel(4);
            reload_part_pictures();
        }
    }
}
