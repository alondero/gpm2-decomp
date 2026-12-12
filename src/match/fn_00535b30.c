// MATCH: exact
// Oracle function at virtual address 0x00535b30. Workflow: docs/MATCHING.md

extern int DAT_0054bb60[];
extern int DAT_0054cca4;
extern int DAT_0054cf90[];
extern int DAT_0071c8dc;
int FUN_00534c60();
int FUN_00534e40();
int __stdcall DdeCreateDataHandle();

int FUN_00535b30(int param_1)
{
    int aa[2];

    aa[0] = 0;
    if (FUN_00534c60(&aa[1],DAT_0054cf90[param_1]) == 0) {
        aa[0] = DdeCreateDataHandle(DAT_0071c8dc,DAT_0054bb60[param_1],DAT_0054cf90[param_1],0,DAT_0054cca4,1,0);
        FUN_00534e40(&aa[1]);
    }
    return aa[0];
}
