// MATCH: exact
// Oracle function at virtual address 0x004cb710.

extern int DAT_005ca010;
int memcpy();

void FUN_004cb710(int buffer, int size)
{
    memcpy(&DAT_005ca010, buffer, size);
}
