// MATCH: exact
// Oracle function at virtual address 0x00534dd0.

extern int allocation_count;
int realloc();

int resize(int *block, int size)
{
    int new_block;

    new_block = realloc(*block, size);
    if (new_block == 0) {
        return 8;
    }
    if (size == 0) {
        allocation_count--;
    } else {
        if (*block == 0) {
            allocation_count++;
        }
    }
    *block = new_block;
    return 0;
}
