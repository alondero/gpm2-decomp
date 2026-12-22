// MATCH: exact
// Oracle function at virtual address 0x00520e50.

extern int coverage_queue_length;

int tv_events_waiting()
{
    return coverage_queue_length;
}
