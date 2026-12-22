// MATCH: exact
// Oracle function at virtual address 0x00407790.

int start_timer();

void start_page_timer(int callback, int rate)
{
    start_timer(callback, rate, 0);
}
