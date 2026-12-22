// MATCH: exact
// Oracle function at virtual address 0x0050abc0.

extern int network_player;
extern int network_mode;
extern int page_draw;
int draw_race_page();
void FUN_0050ac20();
int FUN_0050ac70();
int draw_two_cars_page();

void FUN_0050abc0()
{
    if (network_mode != 0) {
        if (network_player == 0) {
            return;
        }
        if (page_draw == (int)draw_two_cars_page || page_draw == (int)draw_race_page) {
            FUN_0050ac20();
        } else {
            FUN_0050ac70();
        }
    }
}
