// MATCH: exact
// Oracle function at virtual address 0x00509a90.

extern int DAT_0057b2d6;
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void log_network_text(int param_1)
{
    int pp;

    pp = SendMessageA(DAT_0057b2d6, 0x180, 0, param_1);
    SendMessageA(DAT_0057b2d6, 0x186, pp, 0);
}
