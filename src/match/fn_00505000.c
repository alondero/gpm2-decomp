// MATCH: exact
// Oracle function at virtual address 0x00505000.

extern char chat_class_name[];
extern int link_instance;
__declspec(dllimport) int __stdcall UnregisterClassA(int, int);

int unregister_chat_class()
{
    return UnregisterClassA(chat_class_name, link_instance);
}
