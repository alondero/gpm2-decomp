// MATCH: exact
// Oracle function at virtual address 0x004edb60.

extern int movie_picture;
int memset();

void FUN_004edb60()
{
    memset(movie_picture, 0xa, 0xfa00);
}
