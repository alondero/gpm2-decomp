// MATCH: exact
// Oracle function at virtual address 0x00406e20.

extern int DAT_006be744;
extern char DAT_006dd4f8;
extern char DAT_006e8b00;
extern int DAT_006e8eec;
extern char DAT_006e8ef0;
extern char DAT_0071508c;
extern char DAT_007153fc;
int FUN_00407980(void);
int FUN_00408280(unsigned int param_1);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00406e20(int param_1)
{
    if (DAT_006e8ef0 != '\n') {
    }
    else {
        if ((param_1 & 8) == 0) {
            if (((DAT_0071508c & 8) == 8) == 0) {
                FUN_00408280(2);
            }
        }
        DAT_006e8ef0 = 11;
        DAT_006dd4f8 = 10;
        FUN_00407980();
        DAT_006e8eec = 0;
        DAT_006be744 = 0;
        (*(unsigned char *)((char *)&DAT_007153fc + 0)) = DAT_006e8b00;
        if ((param_1 & 4) == 0) {
            FUN_0044d670(0, 0, 0x280, 0x1cb);
        }
    }
}
