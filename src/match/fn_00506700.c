// MATCH: exact
// Oracle function at virtual address 0x00506700.

extern int link_event_handler;
extern int link_packet_handler;
extern int link_extra_handler;

void set_link_handlers(int event_handler, int packet_handler, int extra_handler)
{
    link_packet_handler = packet_handler;
    link_event_handler = event_handler;
    link_extra_handler = extra_handler;
}
