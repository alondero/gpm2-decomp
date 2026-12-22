// MATCH: exact
// Oracle function at virtual address 0x004d2150.

#include "team.h"

extern int network_player;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char season_number;
int show_career_end_page(void);

void show_own_career_end(void)
{
    page_choice_2 = network_player;
    if (season_number == '\n') {
        page_choice_3 = 0x19;
    }
    else if ((unsigned int)teams[page_choice_2].cash <= 0) {
        page_choice_3 = 0x18;
    }
    else {
        page_choice_3 = 0x39;
    }
    show_career_end_page();
}
