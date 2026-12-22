// MATCH: exact
// Oracle function at virtual address 0x004ee5f0.

extern int movie_picture;

void FUN_004ee5f0(int x, int y, char param_3, unsigned short count)
{
    int local_4;

    local_4 = movie_picture;
    local_4 += y * 0x140;
    local_4 += x;
    while (count-- != 0) {
        *(char *)(local_4) = param_3;
        local_4++;
    }
}
