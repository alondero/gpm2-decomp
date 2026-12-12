// MATCH: exact
// Oracle function at virtual address 0x00532820. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00589fa4;
extern short DAT_00645d00;
extern int DAT_0069c994;
void FUN_00533bf0(int value);
int FUN_00506c40();
void FUN_005328d0(int arg);
void FUN_005191d0();

void FUN_00532820()
{
    int data[4];

    DAT_00589fa4 = 0xc8;
    FUN_00533bf0(DAT_0057b2e6);
    if (DAT_0057b2ee != 0) {
        data[0] = 7;
        data[1] = DAT_0069c994;
        data[2] = DAT_00645d00;
        data[3] = DAT_0057b2e6;
        FUN_00506c40(0x1d,0,0xfc,0,data,0x10);
        if (DAT_0057b2e6 != 0 && DAT_0057b2ee == 2) {
            FUN_005328d0(DAT_0069c994);
        }
        goto end;
    } else {
        FUN_005191d0();
    }
end: ;
}
