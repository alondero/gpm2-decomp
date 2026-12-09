// MATCH: exact
// Oracle function at virtual address 0x004057e0. Workflow: docs/MATCHING.md

extern char *DAT_006dd4f4;

void FUN_004057e0(char value)
{
    char *cursor;
    int index;

    cursor = DAT_006dd4f4;
    for (index = 0; index < 0x47b80; index++) {
        *cursor = value;
        cursor++;
    }
}
