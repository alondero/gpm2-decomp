// MATCH: exact
// Oracle function at virtual address 0x004033d0. Workflow: docs/MATCHING.md

#include <windows.h>

int FUN_004033d0(char *param_1, void *param_2, int param_3)
{
    char buf[100];
    int fd;

    fd = _lopen(param_1, 0);
    if (fd == -1) {
        strcpy(buf, "c:\\gpm\\");
        strcat(buf, param_1);
        fd = _lopen(buf, 0);
        if (fd == -1) {
            return 0;
        }
    }
    _hread(fd, param_2, param_3);
    _lclose(fd);
    return 1;
}
