// MATCH: exact
// Oracle function at virtual address 0x00509a90.

extern int log_list;
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void log_network_text(int lparam)
{
    int wparam;

    wparam = SendMessageA(log_list, 0x180, 0, lparam);
    SendMessageA(log_list, 0x186, wparam, 0);
}
