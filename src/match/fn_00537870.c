// MATCH: exact
// Oracle function at virtual address 0x00537870.

extern int dde_wait_is_over;

void __stdcall message_wait_is_over(int param_1, int param_2, int param_3, int param_4)
{
    dde_wait_is_over = 1;
    return;
}
