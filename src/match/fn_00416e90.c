// MATCH: exact
// Oracle function at virtual address 0x00416e90.

#include "network_state.h"

extern int page_choice_1;
extern char staff_kind;
int close_panel();
int show_driver_offer_page();
int show_area();
int finish_network_transfer();
int start_network_transfer();
int wait_for_other_players();

void open_driver_offer()
{
    int header[6];

    staff_kind = 8;
    if (network.mode != 0) {
        close_panel(4);
        show_area(0, 0, 0x280, 0x1cc);
        wait_for_other_players();
        header[4] = 0x47;
        header[0] = staff_kind;
        header[2] = page_choice_1;
        start_network_transfer(0xfe, 0, header, finish_network_transfer);
    } else {
        show_driver_offer_page();
    }
}
