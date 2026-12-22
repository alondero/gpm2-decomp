// MATCH: exact
// Oracle function at virtual address 0x004032e0.

extern char DAT_006dadf0[];
int load_file();
int strcpy();
int strcat();

void FUN_004032e0(char *text, int buffer, int size)
{
    char local[260];

    strcpy(local, DAT_006dadf0);
    strcat(local, text);
    load_file(local, buffer, size);
    return;
}
