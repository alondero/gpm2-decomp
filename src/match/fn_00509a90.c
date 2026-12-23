// MATCH: exact
// Oracle function at virtual address 0x00509a90.

#include "network_state.h"

__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void log_network_text(int lparam)
{
    int wparam;

    wparam = SendMessageA(network.log_list, 0x180, 0, lparam);
    SendMessageA(network.log_list, 0x186, wparam, 0);
}
