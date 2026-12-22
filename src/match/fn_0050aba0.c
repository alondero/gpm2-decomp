// MATCH: exact
// Oracle function at virtual address 0x0050aba0.

extern int waiting_cursor_shown;
int stop_waiting_cursor();

void FUN_0050aba0()
{
    stop_waiting_cursor();
    waiting_cursor_shown = 0;
}
