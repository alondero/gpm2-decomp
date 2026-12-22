// MATCH: exact
// Oracle function at virtual address 0x004d65c0.

void send_packet();
void close_tag_page();

void tag_page_action()
{
    int data;

    data = 4;
    send_packet(0xfc, 0, 0xfe, 0, &data, 4);
    close_tag_page();
}
