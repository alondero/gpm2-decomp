// MATCH: exact
// Oracle function at virtual address 0x0041aef0.

extern char DAT_00692f9c;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_00412a40(void);
int FUN_0041ac80(int param_1, int param_2);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int FUN_00450ad0(void);

void FUN_0041aef0(void)
{
    int local_c;
    int local_8;

    switch(DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        FUN_00412a40();
        break;
    case 2:
        if (DAT_006e8ef0 == '\n') {
            local_8 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
            local_8 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        if (local_8 > 0x64) {
            FUN_00450ad0();
        }
        else {
            if (DAT_0069c994 >= 10) {
                DAT_0069c994 = DAT_0069c994 - 10;
                if (DAT_0069c994 == 0) {
                    FUN_0044fe20(2, 1);
                }
                FUN_0041ac80(1, 1);
            }
            FUN_0044fe90(3, 1);
        }
        break;
    case 3:
        if (DAT_006e8ef0 == '\n') {
            local_c = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
            local_c = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        if (local_c > 0x64) {
            FUN_00450ad0();
        }
        else {
            if (DAT_0069c994 < DAT_0069c998 - 10) {
                DAT_0069c994 = DAT_0069c994 + 10;
                if (DAT_0069c994 + 10 >= DAT_0069c998) {
                    FUN_0044fe20(3, 1);
                }
                FUN_0041ac80(1, 1);
            }
            FUN_0044fe90(2, 1);
        }
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
