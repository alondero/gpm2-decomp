// MATCH: exact
// Oracle function at virtual address 0x00518b90. Workflow: docs/MATCHING.md

extern char DAT_00661210[];
extern unsigned short DAT_0066e508;
extern char DAT_00680420[];
extern int DAT_006e8ed0;
extern int DAT_006f7350;
void FUN_00403340();
void FUN_00518c50();

void FUN_00518b90()
{
    if ((DAT_0066e508 & 8) == 0) {
        FUN_00403340("tmprace.edy",DAT_006e8ed0,0x3de0);
        FUN_00403340("phasebut.edy",DAT_006e8ed0 + 0x3de0,0x2940);
        FUN_00403340("general.edy",DAT_006e8ed0,0x3de0);
        FUN_00403340("racebutt.edy",DAT_006f7350,0x9c40);
        FUN_00403340("slidebar.edy",DAT_00680420,0x120);
        FUN_00403340("carcrash.edy",DAT_00661210,0x1a68);
        FUN_00518c50();
    }
}
