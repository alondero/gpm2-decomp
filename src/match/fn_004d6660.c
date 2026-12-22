// MATCH: exact
// Oracle function at virtual address 0x004d6660.

extern int network_player;
extern int pressed_key;
int move_tag_player();
int send_packet();

void tag_page_key()
{
    int data[3];

    if (network_player == 0) {
        move_tag_player(network_player, pressed_key);
    } else {
        data[0] = 3;
        data[1] = network_player;
        data[2] = pressed_key;
        send_packet(0xfc, 0, 0xfc, 0, data, 0xc);
    }
}
