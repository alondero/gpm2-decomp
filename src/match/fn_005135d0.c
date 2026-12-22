// MATCH: exact
// Oracle function at virtual address 0x005135d0.

int choose_pit_car();
int show_pit_stops_page();

void open_pit_stops_page(int team, int seat, int context)
{
    choose_pit_car(team, seat, context);
    show_pit_stops_page();
}
