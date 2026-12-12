// MATCH: exact
// Oracle function at virtual address 0x00517040. Workflow: docs/MATCHING.md

extern int DAT_0054e12c;
extern int DAT_0067d828;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern signed char DAT_006ad160[];
extern unsigned char DAT_006b47ae[];
extern int DAT_00715090;
extern unsigned char DAT_0071be80[];
extern unsigned short DAT_0071be88[];
extern int DAT_0071be90;
int FUN_00406e20();
int FUN_00441710();
int FUN_0044fe20();
int FUN_0044ff50();
int FUN_005146b0();

void FUN_00517040(void)
{
    int changed;

    changed = 0;
    if (DAT_00715090 == 0) {
        *(short *)((char *)DAT_006b47ae + DAT_0069c994 * 432 +
                   DAT_0071be80[DAT_0071be90] * 2 + DAT_0069c998 * 144) = 100;
        DAT_0067d828 = 1;
        changed = DAT_0067d828;
        DAT_0054e12c = DAT_0071be88[DAT_0071be90] +
            (9 - DAT_006ad160[FUN_00441710(DAT_0069c994) * 76]) * 1000;
    }
    FUN_00406e20(0);
    if (changed != 0) {
        DAT_0071be90 = -1;
        FUN_005146b0(1);
        FUN_0044fe20(FUN_0044ff50(0xc), 1);
        DAT_0067d828 = 1;
    }
}
