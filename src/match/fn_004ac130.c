// MATCH: exact
// Oracle function at virtual address 0x004ac130.

extern int game_folder;
int _chdir();

void FUN_004ac130()
{
    _chdir(&game_folder);
}
