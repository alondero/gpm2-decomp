// MATCH: exact
// Oracle function at virtual address 0x004d6660.

extern int network_player;
extern int pressed_key;
int FUN_004d66d0();
int send_packet();

void FUN_004d6660()
{
    int aa[3];

    if (network_player == 0) {
        FUN_004d66d0(network_player, pressed_key);
    } else {
        aa[0] = 3;
        aa[1] = network_player;
        aa[2] = pressed_key;
        send_packet(0xfc, 0, 0xfc, 0, aa, 0xc);
    }
}
