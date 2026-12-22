// MATCH: exact
// Oracle function at virtual address 0x00402aa0.

extern char timer_call_is_running;

void allow_timer_calls()
{
    timer_call_is_running = 0;
}
