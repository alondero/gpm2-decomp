// MATCH: exact
// Oracle function at virtual address 0x00506800.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int network_player[];
extern int network_players[];

#pragma pack(push, 1)
struct player_record {
    char data[34];
};
#pragma pack(pop)

extern struct player_record link_players[];

int remove_link_player(int param_1)
{
    int i;

    if (network_players[0] <= param_1) {
        return -1;
    }
    for (i = param_1; network_players[0] > i; i++) {
        link_players[i] = link_players[i + 1];
        if (i + 1 == network_player[0]) {
            network_player[0]--;
        }
    }
    if (param_1 == 0) {
        link_players[0].data[0] = 1;
    }
}
