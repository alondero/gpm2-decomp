// MATCH: exact
// Oracle function at virtual address 0x00506800.

extern int network_player[];
extern int network_players[];

#pragma pack(push, 1)
struct player_record {
    char data[34];
};
#pragma pack(pop)

extern struct player_record link_players[];

int FUN_00506800(int param_1)
{
    int pp;

    if (network_players[0] <= param_1) {
        return -1;
    }
    for (pp = param_1; network_players[0] > pp; pp++) {
        link_players[pp] = link_players[pp + 1];
        if (pp + 1 == network_player[0] + 0) {
            network_player[0]--;
        }
    }
    if (param_1 == 0) {
        link_players[0].data[0] = 1;
    }
}
