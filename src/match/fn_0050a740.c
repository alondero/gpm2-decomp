// MATCH: exact
// Oracle function at virtual address 0x0050a740. Workflow: docs/MATCHING.md

__declspec(dllimport) int __stdcall GetVersion();

int FUN_0050a740()
{
    int pp;

    pp = GetVersion();
    if ((unsigned char)pp >= 4 || (((unsigned short)pp) & 0xff00) == 0x5f00) {
        return 1;
    }
    return 0;
}
