// MATCH: exact
// Oracle function at virtual address 0x0051bbe0.

extern int DAT_00717610;
extern int DAT_0057b2ee;
extern int DAT_0054dfbc;
extern int DAT_00589fa4;
extern int DAT_0057b2e6;
extern char DAT_006dc7e0[];
extern int DAT_00713cf0;
extern short DAT_00645d02;
extern short DAT_0067d9d6;
extern signed char DAT_0067db2b;
extern unsigned char DAT_00645fd0;
void FUN_00506c40();
void FUN_00407920();
void FUN_00403340();
void FUN_00533b50();
void FUN_00518c50();
void FUN_0052bcb0();
void FUN_00480420();
void FUN_004875a0();
void FUN_005117d0();
void FUN_00487f10();
void FUN_00513270();
int FUN_0051bd00();
void FUN_005131c0();

void FUN_0051bbe0(void)
{
    if (DAT_00717610 != 0) {
        if (DAT_0057b2ee != 0 && DAT_0054dfbc != 0xc && DAT_0057b2e6 == DAT_00589fa4) {
            FUN_00506c40(0x64, 0, 0xfe, 0, DAT_006dc7e0, 1);
        }
        FUN_00407920();
        FUN_00403340("tinycars.edy", DAT_00713cf0, 0x5a68);
        if (DAT_00645d02 == 1) {
            FUN_00533b50();
            if (DAT_0067d9d6 != 0) {
                FUN_00518c50();
                FUN_0052bcb0();
            } else {
                FUN_00480420();
                if (DAT_0067db2b == 1) {
                    FUN_004875a0();
                }
            }
        } else {
            FUN_005117d0();
            FUN_00487f10();
            if (DAT_0057b2ee != 0) {
                if (DAT_0057b2e6 == 0) {
                    DAT_00645fd0 = 0;
                    FUN_00513270();
                    goto end;
                }
            } else {
                FUN_005131c0(0, FUN_0051bd00(0), 1);
            }
        }
    end:
        ;
    }
}
