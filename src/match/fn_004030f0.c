// MATCH: exact
// Oracle function at virtual address 0x004030f0. Written by tools/match_auto.py.

extern int DAT_006dbc60;
int _itoa();

void FUN_004030f0(int a1)
{
    _itoa(a1, &DAT_006dbc60, 0xa);
}
