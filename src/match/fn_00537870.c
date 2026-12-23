// MATCH: exact
// Oracle function at virtual address 0x00537870.

extern int dde_wait_is_over;

void __stdcall message_wait_is_over(int window, int message, int timer, int time)
{
    dde_wait_is_over = 1;
    return;
}
