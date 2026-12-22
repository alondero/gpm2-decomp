// MATCH: exact
// Oracle function at virtual address 0x004077b0.

int start_timer();

void FUN_004077b0(int callback, int rate)
{
    start_timer(callback, rate, 1);
}
