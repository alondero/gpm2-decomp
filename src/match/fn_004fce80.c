// MATCH: exact
// Oracle function at virtual address 0x004fce80.

int receive_game_packet();
int FUN_00502a10();
int FUN_00503030();
int set_link_handlers();

void use_game_link_handlers()
{
    set_link_handlers(FUN_00502a10, receive_game_packet, FUN_00503030);
}
