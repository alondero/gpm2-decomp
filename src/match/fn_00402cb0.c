// MATCH: exact
// Oracle function at virtual address 0x00402cb0. Workflow: docs/MATCHING.md
#include <windows.h>

extern HWND DAT_006e932c;
int FUN_0044d760();

int FUN_00402cb0(char *format, ...)
{
    char text[128];

    wvsprintfA(text, format, (va_list)(&format + 1));
    FUN_0044d760(DAT_006e932c, text, "Grand Prix Manager 2", 0x2030);
    return 0;
}
