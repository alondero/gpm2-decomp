// MATCH: exact
// Oracle function at virtual address 0x00535b30.

extern int DAT_0054bb60[];
extern int DAT_0054cca4;
extern int DAT_0054cf90[];
extern int DAT_0071c8dc;
int allocate();
int release();
int __stdcall DdeCreateDataHandle();

int FUN_00535b30(int param_1)
{
    int aa[2];

    aa[0] = 0;
    if (allocate(&aa[1], DAT_0054cf90[param_1]) == 0) {
        aa[0] = DdeCreateDataHandle(DAT_0071c8dc, DAT_0054bb60[param_1], DAT_0054cf90[param_1], 0, DAT_0054cca4, 1, 0);
        release(&aa[1]);
    }
    return aa[0];
}
