// MATCH: exact
// Oracle function at virtual address 0x00406ec0.

extern int (*DAT_006be6f4)();
extern unsigned char DAT_006e5720;
extern char DAT_006e575c;
extern unsigned int DAT_00715078;
extern int DAT_00715088;
extern unsigned int DAT_0071508c;
extern int DAT_00715090;
extern unsigned int DAT_00715094;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_004074b0(void);
int FUN_004505d0(void);
int FUN_0046f430(int param_1);

void FUN_00406ec0(void)
{
    DAT_0071508c = DAT_0071508c | 4;
    if (((DAT_00715078 == 0) && (DAT_00715090 == 9999)) ||
        (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 10)) {
        DAT_00715090 = FUN_004074b0();
        if (DAT_00715090 != 9999) {
            if (((((&DAT_006e575c)[DAT_00715090 * 0x40] & 1) == 1) == 0)) {
                if (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 4) {
                    (*DAT_006be6f4)();
                    DAT_00715090 = 9999;
                }
                else if (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 3) {
                    FUN_0046f430(DAT_00715090);
                }
                else if ((*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 9) ||
                    (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 10)) {
                    DAT_00715094 = 5;
                    DAT_0071508c = DAT_0071508c | 1;
                    (*DAT_006be6f4)();
                    DAT_0071508c = DAT_0071508c & 0xfffffffe;
                }
                else {
                    if ((*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 8) ||
                        (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 0x10)) {
                        FUN_004505d0();
                    }
                    if (DAT_00715090 < DAT_00715088 + 0) {
                        FUN_00406830(DAT_00715090, 0x40);
                    }
                }
            }
        }
    }
epilogue:
    ;
}
