// MATCH: exact
// Oracle function at virtual address 0x00512f50.

extern char DAT_00646080[];
extern short DAT_0067dbd4;
int strcpy();
void show_race_message();

void FUN_00512f50(char *text)
{
    int i;

    for (i = 0; i < 9; i++) {
        strcpy(&DAT_00646080[i * 151], &DAT_00646080[(i + 1) * 151]);
    }
    strcpy(DAT_00646080 + 0x54f, text);
    DAT_0067dbd4 = 9;
    show_race_message(0, DAT_0067dbd4);
}
