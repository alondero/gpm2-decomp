// MATCH: exact
// Oracle function at virtual address 0x004037f0. Written by tools/match_auto.py.

extern int DAT_006dbc60;
int FUN_004039a0();
int _ltoa();

int FUN_004037f0(int a1, int a2, int a3, int a4)
{
    _ltoa(a1, &DAT_006dbc60, 0xa);
    return FUN_004039a0(&DAT_006dbc60, a2, a3, a4);
}
