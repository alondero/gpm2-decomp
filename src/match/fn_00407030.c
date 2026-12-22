// MATCH: exact
// Oracle function at virtual address 0x00407030.

extern int (*DAT_006be6f4)();
extern unsigned char DAT_006e5720;
extern unsigned int DAT_00715078;
extern unsigned int DAT_0071508c;
extern unsigned int DAT_00715090;
extern unsigned int DAT_00715094;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_004074b0(void);
int FUN_00450620(void);

void FUN_00407030(void)
{
    DAT_0071508c = DAT_0071508c & 0xfffffffb;
    if ((DAT_00715078 != 0) || (DAT_00715090 == 9999)) {
    }
    else {
        FUN_00406830(DAT_00715090, 0);
        if ((FUN_004074b0() == DAT_00715090) &&
            ((*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) != 8 &&
            (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) != 0x10)))) {
            DAT_00715094 = 4;
            (*DAT_006be6f4)();
        }
        FUN_00450620();
        DAT_00715090 = 9999;
        DAT_0071508c = DAT_0071508c & 0xfd;
    }
}
