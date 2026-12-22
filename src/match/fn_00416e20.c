// MATCH: exact
// Oracle function at virtual address 0x00416e20.

extern short DAT_006dc7e0;
extern int DAT_006e8b04;
int FUN_00450160(int param_1, int param_2);
int FUN_00450270(int param_1, int param_2);

void FUN_00416e20(void)
{
    if (DAT_006dc7e0 == DAT_006e8b04) {
        FUN_00450270(4, 0);
        FUN_00450270(5, 0);
        FUN_00450270(6, 0);
    }
    else {
        FUN_00450160(4, 0);
        FUN_00450160(5, 0);
        FUN_00450160(6, 0);
    }
}
