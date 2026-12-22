// MATCH: exact
// Oracle function at virtual address 0x004d3660.

extern int DAT_00690a00;
extern int DAT_006973c0;
extern char DAT_006e8ef0;
extern int DAT_00713cf0;
extern int DAT_0071508c;
extern int DAT_00715094;
extern int DAT_00719a1c;
extern int FUN_004091c0();
extern int FUN_0040b0a0();
extern int FUN_0044d6a0();

void FUN_004d3660(int param_1)
{
    if ((DAT_006e8ef0 == 0xa ? DAT_0071508c & 1 : DAT_00690a00 & 1) && param_1 == 1) {
        DAT_00719a1c = 1;
    }
    if (DAT_00719a1c != 0) {
        if (param_1 == 1 && (DAT_006e8ef0 == 0xa ? DAT_0071508c & 4 : DAT_00690a00 & 4) && ((DAT_006e8ef0 == 0xa ? DAT_00715094 == 1 : DAT_006973c0 == 1) || (DAT_006e8ef0 == 0xa ? DAT_00715094 == 2 : DAT_006973c0 == 2) || (DAT_006e8ef0 == 0xa ? DAT_0071508c & 1 : DAT_00690a00 & 1))) {
            FUN_004091c0(1, 0x209, 0x181, 0x2a, 0x26, DAT_00713cf0);
        }
        else {
            FUN_004091c0(0, 0x209, 0x181, 0x2a, 0x26, DAT_00713cf0);
        }
        FUN_0044d6a0(0x209, 0x181, 0x2a, 0x26);
        if (!(DAT_006e8ef0 == 0xa ? DAT_0071508c & 4 : DAT_00690a00 & 4)) {
            DAT_00719a1c = 0;
            if (param_1 == 1) {
                FUN_0040b0a0();
            }
        }
    }
}
