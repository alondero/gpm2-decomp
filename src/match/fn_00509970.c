// MATCH: exact
// Oracle function at virtual address 0x00509970. Workflow: docs/MATCHING.md

extern unsigned char DAT_00542310[];
extern int DAT_0057b294;
extern int DAT_0057b2ca;
extern int DAT_0057b2ee;
extern int DAT_0071b974;
extern char DAT_0071b988;
extern char DAT_0071b98c;
extern char DAT_0071b990;
extern unsigned char DAT_0071b9e8;
void FUN_00508950();
void FUN_005093e0();

void FUN_00509970(void)
{
    int oo;
    int ff;
    int rr;

    oo = *(int *)(DAT_0057b2ca + 0x866);
    if (DAT_0071b988 != 0 || oo == 0) {
        return;
    }
    if (DAT_0071b9e8 != 0) {
        return;
    }
    if (DAT_0071b990 > 0 && (DAT_0057b294 == 0 || DAT_0071b974 != 0)) {
    } else {
    }
    if (DAT_0057b2ee == 0x63 || DAT_0057b2ee == 1) {
        ff = 1;
    } else {
        ff = 0;
    }
    if (ff == 0 || DAT_0071b98c == 1) {
        return;
    }
    DAT_0071b9e8 = 1;
    rr = (*(int (__fastcall **)(int,int,int))(oo + 0x5c))(oo,(int)DAT_00542310,0x7f);
    if (*(unsigned int *)(oo + 0x18) > 0) {
        DAT_00542310[*(int *)(oo + 0x18)] = 0;
        if (DAT_00542310[0] == 0xab) {
            FUN_00508950();
        }
    }
    FUN_005093e0();
    DAT_0071b9e8 = 0;
}
