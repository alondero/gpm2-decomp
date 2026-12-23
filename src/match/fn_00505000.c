// MATCH: exact
// Oracle function at virtual address 0x00505000.

#include "network_state.h"

extern char chat_class_name[];
__declspec(dllimport) int __stdcall UnregisterClassA(int, int);

int unregister_chat_class()
{
    return UnregisterClassA(chat_class_name, network.instance);
}
