// MATCH: exact
// Oracle function at virtual address 0x00537f50.

extern int direct_play_interface_id;
extern int network_game;
int __stdcall DirectPlayCreate();

int create_network_game(int provider)
{
    int aa[2];

    aa[0] = 0x80004005;
    aa[1] = 0;
    aa[0] = DirectPlayCreate(provider, &aa[1], 0);
    if (aa[0] == 0 && aa[1] != 0) {
        aa[0] = (*(int (__stdcall **)(int, int *, int *))(*(int *)aa[1]))(aa[1], &direct_play_interface_id, &network_game);
        (*(int (__stdcall **)(int))(*(int *)aa[1] + 8))(aa[1]);
    }
    return aa[0];
}
