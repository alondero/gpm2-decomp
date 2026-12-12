// MATCH: exact
// Oracle function at virtual address 0x00527fb0. Workflow: docs/MATCHING.md

extern int DAT_0066d3ac;
extern char DAT_006e8ef0;
void FUN_00406e20();
void FUN_004875a0();
void FUN_00517190();
int FUN_00520e50();
void FUN_00523390();
void FUN_005270a0();
void FUN_005274b0();
void FUN_00528030();
int FUN_00528050();

void FUN_00527fb0()
{
    DAT_0066d3ac++;
    if (FUN_00528050() <= DAT_0066d3ac) {
        if (DAT_006e8ef0 == 0xa) {
            FUN_00406e20(0);
        }
        FUN_00528030();
        if (FUN_00520e50() != 0) {
            FUN_00517190();
        } else {
            FUN_005270a0();
            FUN_00523390();
            FUN_004875a0();
        }
    } else {
        FUN_00406e20(4);
        FUN_005274b0();
    }
}
