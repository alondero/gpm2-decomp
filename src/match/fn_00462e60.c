// MATCH: exact
// Oracle function at virtual address 0x00462e60.

extern char DAT_006909da;
void show_acquire_part_panel();

void open_acquire_part_panel(char param_1)
{
    DAT_006909da = param_1;
    show_acquire_part_panel();
}
