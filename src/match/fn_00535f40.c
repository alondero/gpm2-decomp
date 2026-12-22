// MATCH: exact
// Oracle function at virtual address 0x00535f40.

extern char DAT_0054ccb0[];
int strcmp();

int FUN_00535f40(char *text)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (strcmp(text, &DAT_0054ccb0[i * 70]) == 0) {
            break;
        }
    }
    return i;
}
