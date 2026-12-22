// MATCH: exact
// Oracle function at virtual address 0x00411b80.

extern unsigned char sent_save_kind;
extern char game_folder[];
int save_or_load();
int send_file();
int wait_for_network();
int sprintf();

void send_saved_game(int param_1)
{
    char name[200];

    sent_save_kind = param_1;
    sprintf(name, "%s\\SaveGame.GPS", game_folder);
    save_or_load(1, name);
    wait_for_network(0x7d0);
    send_file(0xfe, name, param_1);
}
