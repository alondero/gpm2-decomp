// MATCH: exact
// Oracle function at virtual address 0x0050b0c0.

extern short DAT_0061b262;
extern short page_context;
extern short race_view_on;
extern int page_choice_1;
int show_race_list_page();

void FUN_0050b0c0()
{
    page_context = 0;
    page_choice_1 = 12;
    race_view_on = 1;
    DAT_0061b262 = 4;
    show_race_list_page();
}
