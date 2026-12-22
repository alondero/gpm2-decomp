// MATCH: exact
// Oracle function at virtual address 0x004edb60.

extern int DAT_005b03d8;
int memset();

void FUN_004edb60()
{
    memset(DAT_005b03d8, 0xa, 0xfa00);
}
