// MATCH: exact
// Oracle function at virtual address 0x004cb730. Written by tools/match_auto.py.

extern int DAT_005c94e0;
int memcpy();

void FUN_004cb730(int a1, int a2)
{
    memcpy(&DAT_005c94e0, a1, a2);
}
