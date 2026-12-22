// MATCH: exact
// Oracle function at virtual address 0x00477ad0.

int strcpy();
int strlen();

char * trim_name(char *name, char *trimmed)
{
    int local_8;

    local_8 = strlen(name) - 1;
    strcpy(trimmed, name);
    while (local_8 >= 0) {
        if (trimmed[local_8] == ' ') {
            trimmed[local_8] = 0;
            local_8 = local_8 - 1;
        }
        else {
            local_8 = -1;
        }
    }
    return trimmed;
}
