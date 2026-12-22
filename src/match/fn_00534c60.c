// MATCH: exact
// Oracle function at virtual address 0x00534c60.

extern int DAT_0071c7fc;
int malloc();

int allocate(int *pointer, int size)
{
    int buffer;

    buffer = malloc(size);
    if (buffer == 0) {
        return 8;
    }
    *pointer = buffer;
    DAT_0071c7fc++;
    return 0;
}
