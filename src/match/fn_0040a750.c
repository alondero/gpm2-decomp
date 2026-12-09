// MATCH: exact
// Oracle function at virtual address 0x0040a750. Workflow: docs/MATCHING.md
#include <windows.h>

extern HWND DAT_006e932c;

void FUN_0040a750()
{
    WinHelpA(DAT_006e932c, "gpmhelp.hlp", 3, 0);
}
