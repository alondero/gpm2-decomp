// MATCH: exact
// Oracle function at virtual address 0x0046d3d0.

extern int network_mode;
extern int page_choice_1;
extern int page_choice_2;
extern short player_team;
extern unsigned char DAT_006b4809;
int draw_mechanics_bar(unsigned int x, unsigned int y, unsigned int redraw);
int send_car_setup(unsigned int target, unsigned int team, unsigned int seat);
int draw_suspension_choices(int choice, int redraw);
int setup_item_changed(int team, int seat, int item);
unsigned int take_mechanics_work(int team, int work);

void suspension_chosen(char param_1, unsigned char param_2)
{
    if (param_1 != -1) {
        if (take_mechanics_work((int)player_team, 10) != 0) {
            *(char *)((unsigned int)(param_2 - 0x10) + (page_choice_1 * 0x1b0 + 0) + page_choice_2 * 0x90 + (int)&DAT_006b4809) = param_1;
            draw_suspension_choices(param_2 - 0x10, 1);
            draw_mechanics_bar(0x56, 0x3a, 1);
            setup_item_changed(page_choice_1, page_choice_2, 5);
            if (network_mode != 0) {
                send_car_setup(0xfe, page_choice_1, page_choice_2);
            }
        }
    }
}
