// MATCH: exact
// Oracle function at virtual address 0x00520e30.

extern int coverage_queue_length;

void clear_tv_events()
{
    coverage_queue_length = 0;
}
