// MATCH: exact
// Oracle function at virtual address 0x00407920. Workflow: docs/MATCHING.md

extern int DAT_006e932c;
extern int DAT_00715060;
extern int DAT_00715068;
extern int DAT_0071506c;
extern int DAT_0071b1cc;
int FUN_00407840();
int FUN_004edd10();
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_00407920()
{
    DAT_00715068 = 0;
    KillTimer(DAT_006e932c, 1);
    if (DAT_0071b1cc != 0) {
        FUN_004edd10(1);
    }
    if (DAT_0071506c != 0) {
        FUN_00407840(1);
    } else {
        DAT_00715060 = 0;
    }
}
