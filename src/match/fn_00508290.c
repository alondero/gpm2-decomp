// MATCH: exact
// Oracle function at virtual address 0x00508290.

extern int DAT_0055d424;
int close_notice();
__declspec(dllimport) int __stdcall KillTimer(int, int);

void close_timed_notice()
{
    KillTimer(0, DAT_0055d424);
    close_notice();
}
