// MATCH: exact
// Oracle function at virtual address 0x004f4ae0.

extern int class_instance;
int close_windows();
__declspec(dllimport) int __stdcall UnregisterClassA(int, int);

void FUN_004f4ae0()
{
    close_windows();
    UnregisterClassA((int)"ChildClass", class_instance);
}
