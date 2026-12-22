// MATCH: exact
// Oracle function at virtual address 0x00407790.

int start_timer();

void start_page_timer(int a1, int a2)
{
    start_timer(a1, a2, 0);
}
