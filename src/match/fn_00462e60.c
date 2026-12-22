// MATCH: exact
// Oracle function at virtual address 0x00462e60.

extern char acquire_kind;
void show_acquire_part_panel();

void open_acquire_part_panel(char param_1)
{
    acquire_kind = param_1;
    show_acquire_part_panel();
}
