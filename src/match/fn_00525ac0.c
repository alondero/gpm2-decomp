// MATCH: exact
// Oracle function at virtual address 0x00525ac0.

extern int page_choice_1;
int request_race_list_page();

void FUN_00525ac0()
{
    page_choice_1 = 10;
    request_race_list_page();
}
