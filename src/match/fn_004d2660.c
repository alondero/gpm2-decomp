// MATCH: exact
// Oracle function at virtual address 0x004d2660.

extern int page_choice_1;
int draw_page_background();
int FUN_004d2dd0();

void FUN_004d2660()
{
    draw_page_background(0x1d);
    FUN_004d2dd0(page_choice_1);
}
