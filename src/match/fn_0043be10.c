// MATCH: exact
// Oracle function at virtual address 0x0043be10.

extern short game_difficulty;
void show_page();

void difficulty_chosen(char param_1)
{
    if (param_1 != -1) {
        game_difficulty = param_1;
    }
    show_page(0);
}
