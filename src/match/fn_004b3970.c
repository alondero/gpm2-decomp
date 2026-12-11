// MATCH: exact
// Oracle function at virtual address 0x004b3970. Workflow: docs/MATCHING.md

extern unsigned short DAT_007191f4;
extern char DAT_005caf64;
int __stdcall mciSendCommandA(int, int, int, int);

void FUN_004b3970()
{
    if (DAT_007191f4 != 0) {
        mciSendCommandA(DAT_007191f4, 0x855, 2, 0);
        DAT_005caf64 = 0;
    }
}
