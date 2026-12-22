// MATCH: exact
// Oracle function at virtual address 0x00506700.

extern int link_event_handler;
extern int link_packet_handler;
extern int DAT_0057b2fa;

void set_link_handlers(int a1, int a2, int a3)
{
    link_packet_handler = a2;
    link_event_handler = a1;
    DAT_0057b2fa = a3;
}
