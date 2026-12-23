// MATCH: exact
// Oracle function at virtual address 0x00506790.

extern int network_player;
extern int network_players;

#pragma pack(push, 1)
struct player_record {
    char data[34];
};
#pragma pack(pop)

extern struct player_record link_players[];

int join_link_players(struct player_record *player)
{
    int unread;

    unread = 0;
    if (network_players >= 4) {
        return -1;
    }
    network_player = network_players;
    network_player = *(short *)((char *)player + 2);
    link_players[network_player] = *player;
    return network_player;
}
