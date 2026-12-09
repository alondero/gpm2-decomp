// MATCH: exact
// Oracle function at virtual address 0x00465570. Written by tools/match_auto.py.

extern char DAT_006dd4f8;
int FUN_00403d00();
int FUN_00411d00();

void FUN_00465570(int a1)
{
    FUN_00411d00();
    DAT_006dd4f8 = 10;
    FUN_00403d00(a1, 0x140, 4, 7);
}
