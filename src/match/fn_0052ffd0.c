// MATCH: exact
// Oracle function at virtual address 0x0052ffd0. Workflow: docs/MATCHING.md

extern int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern char DAT_0069cf30[];
void FUN_00522da0();

void FUN_0052ffd0(int param_1,int param_2)
{
    if (param_2 != 0 && DAT_0066dc37 == 5) {
        FUN_00522da0(DAT_0069cf30,param_1,0,0,param_2 / 1000,(param_2 - (param_2 / 1000) * 1000) / 100,
            *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8));
    }
}
