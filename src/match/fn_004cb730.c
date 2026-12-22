// MATCH: exact
// Oracle function at virtual address 0x004cb730.

extern int DAT_005c94e0;
int memcpy();

void FUN_004cb730(int buffer, int size)
{
    memcpy(&DAT_005c94e0, buffer, size);
}
