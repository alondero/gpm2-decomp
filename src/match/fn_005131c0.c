// MATCH: exact
// Oracle function at virtual address 0x005131c0.

extern int DAT_0054e12c;
extern unsigned char DAT_006515d4[];
extern short race_view_on;
extern int DAT_0067d828;
extern short two_cars_view_on;
extern unsigned char race_page_open;
int palette_is_black();
void FUN_004a20c0(void (*param_1)(), int param_2);
void FUN_00513600(int param_1, int param_2, int param_3);
void show_pit_stops_page();
void FUN_00516460();

void FUN_005131c0(int player, int a, int b)
{
    if (race_view_on == 0 && two_cars_view_on == 0) {
        return;
    }
    DAT_0067d828 = 0;
    DAT_0054e12c = 0;
    race_page_open = 0;
    if (*(short *)(DAT_006515d4 + player * 0x62) & 1) {
        FUN_00516460();
    } else {
        FUN_00513600(player, a, b);
        if (palette_is_black() != 0) {
            FUN_004a20c0(show_pit_stops_page, 0);
        } else {
            show_pit_stops_page();
        }
    }
}
