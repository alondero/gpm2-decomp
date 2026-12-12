// MATCH: exact
// Oracle function at virtual address 0x00516460. Workflow: docs/MATCHING.md

extern int DAT_0071be78;
extern int DAT_0057b2ee;
extern int DAT_0057b2e6;
extern short DAT_006dc7e0;
extern signed char DAT_0067db2b;
extern int DAT_0071875c;
extern unsigned char DAT_0067d9c6;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern short DAT_00645d00;
extern unsigned char DAT_0066d268;
extern unsigned char DAT_00715080;
void FUN_00531520(int);
void FUN_00533b50();
void FUN_005166c0();
void FUN_005165f0();
void FUN_00481790();
int FUN_004449a0(int);
void FUN_00518b90();
void FUN_0050add0(int);
void FUN_005131c0(int,int,int);

void FUN_00516460()
{
    int result;

    DAT_0071be78 = 0;
    if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
        FUN_00531520(DAT_006dc7e0);
    }
    if (DAT_0057b2ee != 0) {
        if (DAT_0067db2b != 0 || DAT_0071875c == 0) {
            FUN_00533b50();
            FUN_005166c0();
        } else {
            DAT_0067d9c6 = 1;
            FUN_005165f0();
        }
    } else {
        if (DAT_0066dc37 == 5 && DAT_0067db2b != 0) {
            FUN_00481790();
            return;
        }
        if ((DAT_0066e508 & 8) == 0 &&
            (DAT_0066dc37 == 4 || DAT_0066dc37 == 5) &&
            DAT_0067db2b == 0 &&
            FUN_004449a0(DAT_0069c994) == 0) {
            DAT_00645d00 = DAT_0069c99c;
            FUN_00518b90();
            FUN_0050add0(0);
            return;
        }
        result = FUN_004449a0(DAT_0069c994);
        if (result == 0 || DAT_0067db2b != 0) {
            FUN_005166c0();
        } else {
            DAT_0066d268 = 1;
            DAT_00715080 = 0;
            DAT_0069c994 = result;
            FUN_005131c0(DAT_0069c994,0,1);
        }
    }
}
