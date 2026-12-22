// MATCH: exact
// Oracle function at virtual address 0x004030f0.

extern int DAT_006dbc60;
int _itoa();

void FUN_004030f0(int number)
{
    _itoa(number, &DAT_006dbc60, 0xa);
}
