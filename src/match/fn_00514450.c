// MATCH: exact
extern int DAT_00715078;
extern int DAT_00717610;
int FUN_00450060();
void FUN_00514fd0();

void FUN_00514450()
{
    if (DAT_00715078 == 0x20 && FUN_00450060(2) == 0) {
        DAT_00717610 = 2;
        FUN_00514fd0();
        DAT_00715078 = 0;
    }
}
