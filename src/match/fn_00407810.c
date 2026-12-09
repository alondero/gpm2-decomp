// MATCH: exact
// Oracle function at virtual address 0x00407810. Written by tools/match_auto.py.

extern int DAT_00713d3c;
extern int DAT_0071506c;
int FUN_00407840();

void FUN_00407810(int a1, int a2)
{
    DAT_00713d3c = a1;
    DAT_0071506c = a2;
    FUN_00407840(1);
}
