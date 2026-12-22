// MATCH: exact
// Oracle function at virtual address 0x004057e0.

extern char *framebuffer;

void FUN_004057e0(char value)
{
    char *cursor;
    int index;

    cursor = framebuffer;
    for (index = 0; index < 0x47b80; index++) {
        *cursor = value;
        cursor++;
    }
}
