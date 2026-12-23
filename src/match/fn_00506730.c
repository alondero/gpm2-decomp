// MATCH: exact
// Oracle function at virtual address 0x00506730.

extern int link_event_handler;

void set_link_event_handler(int handler)
{
    link_event_handler = handler;
}
