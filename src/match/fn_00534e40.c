// MATCH: exact
// Oracle function at virtual address 0x00534e40.

extern int DAT_0071c7fc;
int free();

void release(int *pointer)
{
    free(*pointer);
    *pointer = 0;
    DAT_0071c7fc--;
}
