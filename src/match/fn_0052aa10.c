// MATCH: exact
// Oracle function at virtual address 0x0052aa10.

extern short focus_car;
extern unsigned char DAT_0067db2a;
extern int DAT_0069c994;
extern int DAT_006be738;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
void FUN_0050ac70();
void FUN_004f8bf0();
void FUN_00411d80();
void FUN_0052aa70();

void FUN_0052aa10()
{
    FUN_0050ac70();
    FUN_004f8bf0();
    DAT_0067db2a = 0;
    DAT_0069c994 = focus_car;
    DAT_006dc704 = DAT_006e8ed0;
    DAT_006dc704 = DAT_006be738;
    FUN_00411d80("dumgame.pcx", 4);
    FUN_0052aa70(focus_car);
}
