// MATCH: exact
// Oracle function at virtual address 0x004ee560.

extern char *movie_picture;

void FUN_004ee560(int param_1, int param_2, char y)
{
    movie_picture[param_2 * 320 + param_1] = y;
}
