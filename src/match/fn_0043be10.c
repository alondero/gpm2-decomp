// MATCH: exact
// Oracle function at virtual address 0x0043be10.

extern short game_difficulty;
void show_page();

void difficulty_chosen(char difficulty)
{
    if (difficulty != -1) {
        game_difficulty = difficulty;
    }
    show_page(0);
}
