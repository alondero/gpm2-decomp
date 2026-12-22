// MATCH: exact
// Oracle function at virtual address 0x00508000.

void close_notice();
void FUN_00504ca0();
void show_career_options_page();

void FUN_00508000(int param_1)
{
    if (param_1 == 0) {
        close_notice();
        FUN_00504ca0();
        show_career_options_page();
    }
}
