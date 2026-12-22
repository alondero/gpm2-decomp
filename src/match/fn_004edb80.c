// MATCH: exact
// Oracle function at virtual address 0x004edb80.

extern int DAT_005b03d8;
int memcpy();

void FUN_004edb80(int buffer)
{
    memcpy(DAT_005b03d8, buffer, 0xfa00);
}
