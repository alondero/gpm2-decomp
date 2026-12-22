// MATCH: exact
// Oracle function at virtual address 0x004070e0.

extern int (*DAT_006be6f4)();
extern char DAT_006e5720;
extern int DAT_00715078;
extern int DAT_00715088;
extern int DAT_0071508c;
extern int DAT_00715090;
extern int DAT_00715094;
extern int DAT_00715098;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_004074b0(void);

void FUN_004070e0(void)
{
    int iVar1;

    iVar1 = FUN_004074b0();
    if (((DAT_00715090 < (&DAT_00715088)[0]) && (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 10)) &&
        (DAT_00715090 != iVar1)) {
        DAT_00715094 = 3;
        (*DAT_006be6f4)();
        DAT_00715090 = 9999;
    }
    else if (((DAT_00715090 > (DAT_00715088 + 0)) && (iVar1 < DAT_00715088)) &&
        (((DAT_0071508c & 0x10) == 0x10) && (*(int *)(&DAT_006e5720 + iVar1 * 0x40) == 10))) {
        if ((DAT_00715094 == 3) || (DAT_00715094 == 0)) {
            DAT_00715094 = 1;
        }
        else {
            DAT_00715094 = 2;
        }
        DAT_00715090 = iVar1;
        (*DAT_006be6f4)();
    }
    else {
        if (!(((DAT_00715078 == 0) && (DAT_00715090 != 0x270f)) && (DAT_00715090 != -1))) {
        }
        else {
            if (DAT_00715090 == iVar1) {
                if (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 9) {
                    DAT_0071508c = DAT_0071508c | 2;
                    DAT_0071508c = DAT_0071508c & 0xfe;
                    (*DAT_006be6f4)();
                }
                else if (DAT_00715098 != 0x40) {
                    DAT_00715098 = 0x40;
                    FUN_00406830(DAT_00715090, DAT_00715098);
                }
            }
            else if (DAT_00715098 != 0) {
                DAT_00715098 = 0;
                FUN_00406830(DAT_00715090, DAT_00715098);
            }
        }
    }
}
