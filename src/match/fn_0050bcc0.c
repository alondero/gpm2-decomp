// MATCH: exact
// Oracle function at virtual address 0x0050bcc0. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern short DAT_0066d3bc;
extern short DAT_0066de62;
extern unsigned char DAT_0066d260;
extern short DAT_0067d82e;
extern short DAT_0067d9d6;
extern char DAT_0067db2b;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
void FUN_004076a0();
void FUN_00480420();
void FUN_004875a0();
void FUN_0050bd90();
void FUN_0050be40();
void FUN_0050c2f0();
void FUN_00518b90();
void FUN_00523150();
void FUN_0052bcb0();
void FUN_005329d0();

void FUN_0050bcc0(void)
{
    FUN_004076a0();
    if (DAT_0057b2ee != 0) {
        FUN_005329d0(0,0,0x73,0,0);
    }
    FUN_0050bd90();
    FUN_0050be40(0);
    DAT_0066d3bc = 0;
    DAT_0066de62 = 0;
    DAT_0066d260 = 0;
    DAT_0067d82e = 0;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_0050c2f0();
    if (DAT_0067d9d6 != 0) {
        FUN_0052bcb0();
    } else {
        FUN_00518b90();
        FUN_00480420();
        if (DAT_0057b2ee != 0 && DAT_0057b2ee == 2) {
            FUN_00523150();
        }
        if (DAT_0067db2b != 0) {
            FUN_004875a0();
        }
    }
}
