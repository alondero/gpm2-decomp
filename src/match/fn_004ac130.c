// MATCH: exact
// Oracle function at virtual address 0x004ac130.

extern int game_folder;
int _chdir();

void return_to_game_folder()
{
    _chdir(&game_folder);
}
