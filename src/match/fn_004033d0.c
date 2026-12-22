// MATCH: exact
// Oracle function at virtual address 0x004033d0.

#include <windows.h>

int load_file_or_default(char *name, void *param_2, int param_3)
{
    char buf[100];
    int fd;

    fd = _lopen(name, 0);
    if (fd == -1) {
        strcpy(buf, "c:\\gpm\\");
        strcat(buf, name);
        fd = _lopen(buf, 0);
        if (fd == -1) {
            return 0;
        }
    }
    _hread(fd, param_2, param_3);
    _lclose(fd);
    return 1;
}
