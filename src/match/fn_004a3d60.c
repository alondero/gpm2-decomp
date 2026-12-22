// MATCH: exact
// Oracle function at virtual address 0x004a3d60.

extern int page_choice_1;
int show_race_announcement_page();

void announce_next_race()
{
    page_choice_1 = 1;
    show_race_announcement_page();
}
