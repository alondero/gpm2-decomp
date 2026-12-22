// MATCH: exact
// Oracle function at virtual address 0x00411b80.

extern unsigned char DAT_00589fc8;
extern char game_folder[];
int save_or_load();
int send_file();
int wait_for_network();
int sprintf();

void send_saved_game(int param_1)
{
    char name[200];

    DAT_00589fc8 = param_1;
    sprintf(name, "%s\\SaveGame.GPS", game_folder);
    save_or_load(1, name);
    wait_for_network(0x7d0);
    send_file(0xfe, name, param_1);
}
