// MATCH: exact
// Oracle function at virtual address 0x004077b0.

int start_timer();

void start_second_timer(int callback, int rate)
{
    start_timer(callback, rate, 1);
}
