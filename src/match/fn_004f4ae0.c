// MATCH: exact
// Oracle function at virtual address 0x004f4ae0.

extern char child_class_name[];
extern int class_instance;
int close_windows();
__declspec(dllimport) int __stdcall UnregisterClassA(int, int);

void unregister_window_class()
{
    close_windows();
    UnregisterClassA(child_class_name, class_instance);
}
