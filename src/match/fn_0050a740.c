// MATCH: exact
// Oracle function at virtual address 0x0050a740.

__declspec(dllimport) int __stdcall GetVersion();

int windows_has_new_shell()
{
    int pp;

    pp = GetVersion();
    if ((unsigned char)pp >= 4 || (((unsigned short)pp) & 0xff00) == 0x5f00) {
        return 1;
    }
    return 0;
}
