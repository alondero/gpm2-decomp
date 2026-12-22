// MATCH: exact
// Oracle function at virtual address 0x00411b50.

void stop_link_timer();
void set_cursor();
void release_input();
void FUN_00411ac0();

void __stdcall FUN_00411b50(int param_1, int param_2, int param_3, int param_4)
{
    stop_link_timer();
    set_cursor(0x7f00);
    release_input();
    FUN_00411ac0();
}
