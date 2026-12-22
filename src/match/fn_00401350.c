// MATCH: exact
// Oracle function at virtual address 0x00401350.

extern int DAT_006dc710;
extern int DAT_006dc714;
int save_or_load();

int FUN_00401350()
{
    int result;

    if (DAT_006dc714 != 0) {
        DAT_006dc714 = 0;
        result = save_or_load(8, (char *)&DAT_006dc710 + 8);
        return result == 0;
    } else {
        return 0;
    }
}
