// MATCH: exact
// Oracle function at virtual address 0x00506730.

extern int link_event_handler;

void FUN_00506730(int a1)
{
    link_event_handler = a1;
}
