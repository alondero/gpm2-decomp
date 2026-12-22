// MATCH: exact
// Oracle function at virtual address 0x00411d30.

extern char DAT_006dadf0[];
int load_backdrop();
int strcpy();
int strcat();

void FUN_00411d30(int name, int flags)
{
    char text[260];

    strcpy(text, DAT_006dadf0);
    strcat(text, name);
    load_backdrop(name, flags);
    return;
}
