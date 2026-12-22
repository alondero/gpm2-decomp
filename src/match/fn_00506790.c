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

int FUN_00506790(struct player_record *param_1)
{
    int pp;

    pp = 0;
    if (network_players >= 4) {
        return -1;
    }
    network_player = network_players;
    network_player = *(short *)((char *)param_1 + 2);
    link_players[network_player] = *param_1;
    return network_player;
}
