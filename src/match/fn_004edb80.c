// MATCH: exact
// Oracle function at virtual address 0x004edb80.

extern int DAT_005b03d8;
int memcpy();

void FUN_004edb80(int a1)
{
    memcpy(DAT_005b03d8, a1, 0xfa00);
}
