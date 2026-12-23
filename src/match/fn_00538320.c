// MATCH: exact
// Oracle function at virtual address 0x00538320.

extern int network_game;

int direct_play_packet_limit()
{
    int unread_8;
    int aa[11];

    aa[0] = 0x28;
    unread_8 = (*(int (__stdcall **)(int, int *, int))(*(int *)network_game + 0x38))(network_game, aa, 1);
    return aa[2];
}
