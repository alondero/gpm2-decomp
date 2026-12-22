// MATCH: exact
// Oracle function at virtual address 0x00411780.

void FUN_004119f0();
void release_input();
void set_cursor();
void FUN_004117b0();

void __stdcall FUN_00411780(int param_1, int param_2, int param_3, int param_4)
{
    FUN_004119f0();
    release_input();
    set_cursor(0x7f00);
    FUN_004117b0();
}
