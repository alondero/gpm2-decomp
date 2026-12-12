// MATCH: exact
// Oracle function at virtual address 0x005166c0. Workflow: docs/MATCHING.md

extern short DAT_00638cf0;
extern short DAT_00645d00;
extern short DAT_0067d9d6;
extern char DAT_0067db2b;
extern short DAT_0067db2c;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
int FUN_004a1f20();
void FUN_00518b90();
void FUN_0050c2f0();
void FUN_0052bcb0();
void FUN_00480420();
void FUN_004875a0();

void FUN_005166c0()
{
    DAT_00645d00 = FUN_004a1f20(DAT_0069c998,DAT_0069c994);
    DAT_0067db2c = DAT_0069c998;
    DAT_00638cf0 = DAT_0069c994;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00518b90();
    FUN_0050c2f0();
    if (DAT_0067d9d6 != 0) {
        FUN_0052bcb0();
    } else {
        FUN_00480420();
    }
    if (DAT_0067db2b != 0) {
        FUN_004875a0();
    }
}
