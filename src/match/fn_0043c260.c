// MATCH: exact
// Oracle function at virtual address 0x0043c260.

extern char DAT_00692f9c;
extern int DAT_0069c994;
extern char DAT_0069eb3b;
extern char DAT_0069f98a;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern char DAT_00716256;
extern int DAT_00717610;
extern short _DAT_00716254;
int FUN_00406e20(unsigned char param_1);
int FUN_0043b8a0(void);
int FUN_0043c0e0(int param_1, int param_2);
int FUN_0043c3a0(void);
int FUN_0043cc80(void);

void FUN_0043c260(void)
{
    struct {
        int value;
        int old;
    } f;

    switch(DAT_00715090) {
    case 0:
        FUN_00406e20(4);
        DAT_0069eb3b = 0;
        (&DAT_0069eb3b)[DAT_0069c994 * 0xe78] = 1;
        _DAT_00716254 = 10;
        (&DAT_0069f98a)[DAT_0069c994 * 0xe78] = DAT_00716256;
        FUN_0043c3a0();
        FUN_0043cc80();
        break;
    case 1:
        FUN_00406e20(4);
        FUN_0043b8a0();
        break;
    default:
        f.old = DAT_0069c994;
        if ((int)(char)DAT_006e8ef0 == 10) {
            f.value = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
            f.value = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        DAT_0069c994 = f.value - 2;
        if (f.old != ((&DAT_0069c994)[0] + 0)) {
            FUN_0043c0e0(f.old, 1);
            FUN_0043c0e0(DAT_0069c994, 1);
        }
        break;
    }
}
