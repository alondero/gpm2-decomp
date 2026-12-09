// MATCH: exact
// Oracle function at virtual address 0x0040fba0. Written by tools/match_auto.py.

extern int DAT_006dd4f4;
int memset();

void FUN_0040fba0()
{
    memset(DAT_006dd4f4, 0xa, 0x47b80);
}
