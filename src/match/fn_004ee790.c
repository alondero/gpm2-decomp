// MATCH: exact
// Oracle function at virtual address 0x004ee790.

extern int movie_file;
__declspec(dllimport) int __stdcall _lopen(int, int);

int FUN_004ee790(int name)
{
    movie_file = _lopen(name, 0);
    if (movie_file == -1) {
        return -4;
    }
    return 0;
}
