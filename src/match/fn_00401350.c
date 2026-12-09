// MATCH: todo
// Oracle function at virtual address 0x00401350. Workflow: docs/MATCHING.md

extern int DAT_006dc710;
extern int DAT_006dc714;
int FUN_004ac150();

int FUN_00401350()
{
    int result;

    if (DAT_006dc714 != 0) {
        DAT_006dc714 = 0;
        result = FUN_004ac150(8, (char *)&DAT_006dc710 + 8);
        if (result == 0) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
