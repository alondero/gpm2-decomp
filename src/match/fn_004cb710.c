// MATCH: exact
// Oracle function at virtual address 0x004cb710. Written by tools/match_auto.py.

extern int DAT_005ca010;
int memcpy();

void FUN_004cb710(int a1, int a2)
{
    memcpy(&DAT_005ca010, a1, a2);
}
